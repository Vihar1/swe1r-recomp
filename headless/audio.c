/* The parts of Aureal A3D that swrSound.c uses, as a small software mixer. Volume falls off with
   distance and pans left/right for 3D sources. No Doppler, reflections or filtering. */
#include <math.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "types.h"
#include "globals.h"
#include "Swr/swrSound.h"
#include "audio.h"

#define MODE_2D 0x20 /* A3DSOURCE_RENDERMODE_NATIVE */
#define MAX_SOURCES 512
typedef struct { uint8_t *data; int size, refs; } Buffer;
typedef struct {
    struct IA3dSourceVtbl *lpVtbl; /* must be first: the game calls through it */
    Buffer *buf;
    int channels, bits, rate, playing, loop, positioned;
    DWORD type, mode;
    double frame; /* play position, in sample frames */
    float gain, pitch, pan[2], pos[3], min_dist, max_dist, rolloff;
} Src;

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static Src *sources[MAX_SOURCES];
static float master = 1.0f, world_rolloff = 1.0f, ear[3], front[3] = { 0, 0, -1 }, up[3] = { 0, 1, 0 };

static int noop(void) { return 0; }
#define FILL(table) for (size_t i = 0; i < sizeof table / sizeof(void *); i++) ((void **)&table)[i] = (void *)noop

/* ---- source ---- */
static struct IA3dSourceVtbl source_vtbl;
static Src *S(IA3dSource *p) { return (Src *)p; }

static Src *new_source(void) {
    Src *s = calloc(1, sizeof *s);
    if (!s) return NULL;
    s->lpVtbl = &source_vtbl;
    s->channels = 1; s->bits = 16; s->rate = 22050;
    s->gain = s->pitch = s->pan[0] = s->pan[1] = s->rolloff = 1.0f;
    s->min_dist = 1.0f; s->max_dist = 1e9f;
    pthread_mutex_lock(&lock);
    int i = 0;
    while (i < MAX_SOURCES && sources[i]) i++;
    if (i < MAX_SOURCES) sources[i] = s;
    pthread_mutex_unlock(&lock);
    if (i == MAX_SOURCES) { free(s); return NULL; }
    return s;
}
static ULONG src_release(IA3dSource *p) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < MAX_SOURCES; i++)
        if (sources[i] == S(p)) sources[i] = NULL;
    Buffer *b = S(p)->buf;
    if (b && --b->refs == 0) { free(b->data); free(b); }
    pthread_mutex_unlock(&lock);
    free(p);
    return 0;
}
static HRESULT src_alloc(IA3dSource *p, int size) {
    Buffer *b = calloc(1, sizeof *b);
    if (!b || size <= 0 || !(b->data = calloc(1, size))) { free(b); return -1; }
    b->size = size; b->refs = 1; S(p)->buf = b;
    return 0;
}
static HRESULT src_format(IA3dSource *p, LPVOID format) {
    const uint8_t *f = format; /* WAVEFORMATEX */
    uint16_t channels, bits; uint32_t rate;
    memcpy(&channels, f + 2, 2); memcpy(&rate, f + 4, 4); memcpy(&bits, f + 14, 2);
    if (channels < 1 || channels > 2 || (bits != 8 && bits != 16) || !rate) return -1;
    S(p)->channels = channels; S(p)->bits = bits; S(p)->rate = rate;
    return 0;
}
static HRESULT src_type(IA3dSource *p, LPDWORD out) { *out = S(p)->type; return 0; }
static HRESULT src_lock(IA3dSource *p, DWORD at, DWORD bytes, LPVOID *ptr, LPDWORD len, LPVOID *ptr2, LPDWORD len2, DWORD flags) {
    Buffer *b = S(p)->buf;
    if (!b || at >= (DWORD)b->size) return -1;
    *ptr = b->data + at;
    *len = bytes < b->size - at ? bytes : b->size - at;
    if (ptr2) *ptr2 = NULL;
    if (len2) *len2 = 0;
    return 0;
}
static HRESULT src_play(IA3dSource *p, int loop) { S(p)->loop = loop; S(p)->playing = 1; return 0; }
static HRESULT src_stop(IA3dSource *p) { S(p)->playing = 0; return 0; }
static HRESULT src_rewind(IA3dSource *p) { S(p)->frame = 0; return 0; }
static HRESULT src_wavepos(IA3dSource *p, LPDWORD out) { *out = (DWORD)S(p)->frame * S(p)->channels * S(p)->bits / 8; return 0; }
static HRESULT src_position(IA3dSource *p, A3DVAL x, A3DVAL y, A3DVAL z) {
    S(p)->pos[0] = x; S(p)->pos[1] = y; S(p)->pos[2] = z; S(p)->positioned = 1; return 0;
}
static HRESULT src_minmax(IA3dSource *p, A3DVAL min, A3DVAL max, DWORD behaviour) { S(p)->min_dist = min; S(p)->max_dist = max; return 0; }
static HRESULT src_gain(IA3dSource *p, A3DVAL g) { S(p)->gain = g; return 0; }
static HRESULT src_pitch(IA3dSource *p, A3DVAL v) { S(p)->pitch = v; return 0; }
static HRESULT src_rolloff(IA3dSource *p, A3DVAL v) { S(p)->rolloff = v; return 0; }
static HRESULT src_set_mode(IA3dSource *p, DWORD m) { S(p)->mode = m; return 0; }
static HRESULT src_get_mode(IA3dSource *p, LPDWORD m) { *m = S(p)->mode; return 0; }
static HRESULT src_status(IA3dSource *p, LPDWORD out) { *out = S(p)->playing ? 1 : 0; return 0; }
static HRESULT src_pan(IA3dSource *p, DWORD n, LPA3DVAL v) { if (n >= 2) { S(p)->pan[0] = v[0]; S(p)->pan[1] = v[1]; } return 0; }

/* ---- listener ---- */
static HRESULT ear_position(IA3dListener *p, A3DVAL x, A3DVAL y, A3DVAL z) { ear[0] = x; ear[1] = y; ear[2] = z; return 0; }
static HRESULT ear_orientation(IA3dListener *p, A3DVAL fx, A3DVAL fy, A3DVAL fz, A3DVAL ux, A3DVAL uy, A3DVAL uz) {
    front[0] = fx; front[1] = fy; front[2] = fz; up[0] = ux; up[1] = uy; up[2] = uz; return 0;
}
static struct IA3dListenerVtbl listener_vtbl;
static struct { struct IA3dListenerVtbl *lpVtbl; } listener = { &listener_vtbl };

/* ---- device ---- */
static HRESULT dev_query(IA3d4 *p, IID *iid, void **out) { *out = &listener; return 0; }
static HRESULT dev_new(IA3d4 *p, DWORD flags, LPA3DSOURCE *out) {
    Src *s = new_source();
    if (!s) return -1;
    s->type = flags;
    *out = (IA3dSource *)s;
    return 0;
}
static HRESULT dev_duplicate(IA3d4 *p, LPA3DSOURCE from, LPA3DSOURCE *out) {
    Src *s = new_source(), *o = S(from);
    if (!s) return -1;
    s->buf = o->buf; if (s->buf) s->buf->refs++;
    s->channels = o->channels; s->bits = o->bits; s->rate = o->rate; s->type = o->type; s->mode = o->mode;
    s->min_dist = o->min_dist; s->max_dist = o->max_dist; s->gain = o->gain; s->pitch = o->pitch;
    *out = (IA3dSource *)s;
    return 0;
}
static HRESULT dev_set_gain(IA3d4 *p, A3DVAL g) { master = g; return 0; }
static HRESULT dev_get_gain(IA3d4 *p, LPA3DVAL g) { *g = master; return 0; }
static HRESULT dev_rolloff(IA3d4 *p, A3DVAL v) { world_rolloff = v; return 0; }
static struct IA3d4Vtbl device_vtbl;
static struct { struct IA3d4Vtbl *lpVtbl; } device = { &device_vtbl };

int a3d_CoInitialize(void) { return 0; }
int a3d_CoCreateInstance(void *clsid, IA3d4 **out, void *outer, int iid) {
    FILL(source_vtbl); FILL(listener_vtbl); FILL(device_vtbl);
    struct IA3dSourceVtbl *s = &source_vtbl;
    s->Release = src_release; s->AllocateAudioData = src_alloc; s->SetAudioFormat = src_format; s->GetType = src_type;
    s->Lock = src_lock; s->Play = src_play; s->Stop = src_stop; s->Rewind = src_rewind; s->GetWavePosition = src_wavepos;
    s->SetPosition3f = src_position; s->SetMinMaxDistance = src_minmax; s->SetGain = src_gain; s->SetPitch = src_pitch;
    s->SetDistanceModelScale = src_rolloff; s->SetRenderMode = src_set_mode; s->GetRenderMode = src_get_mode;
    s->GetStatus = src_status; s->SetPanValues = src_pan;
    listener_vtbl.SetPosition3f = ear_position; listener_vtbl.SetOrientation6f = ear_orientation;
    device_vtbl.QueryInterface = dev_query; device_vtbl.NewSource = dev_new; device_vtbl.DuplicateSource = dev_duplicate;
    device_vtbl.SetOutputGain = dev_set_gain; device_vtbl.GetOutputGain = dev_get_gain; device_vtbl.SetDistanceModelScale = dev_rolloff;
    *out = (IA3d4 *)&device;
    return 0;
}

/* The game's music thread is not run; do its job from the main loop when playback changes halves. */
void audio_update(void) {
    static int last_half = -1;
    Src *s = (Src *)iA3DSource_ptr;
    if (!s || !s->playing) { last_half = -1; return; }
    DWORD pos; src_wavepos((IA3dSource *)s, &pos);
    int half = pos >= 0x15888;
    if (last_half >= 0 && half != last_half) swrSound_UpdateStreaming();
    last_half = half;
}

static void volumes(const Src *s, float *left, float *right) {
    float l = s->gain * master, r = l;
    if (s->mode == MODE_2D || !s->positioned) {
        l *= s->pan[0]; r *= s->pan[1];
    } else {
        float d[3] = { s->pos[0] - ear[0], s->pos[1] - ear[1], s->pos[2] - ear[2] };
        float dist = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        float side[3] = { front[1] * up[2] - front[2] * up[1], front[2] * up[0] - front[0] * up[2], front[0] * up[1] - front[1] * up[0] };
        float pan = dist > 0.001f ? (d[0] * side[0] + d[1] * side[1] + d[2] * side[2]) / dist : 0;
        float near = s->min_dist > 0.001f ? s->min_dist : 0.001f;
        float far = dist < s->max_dist ? dist : s->max_dist;
        float fade = far > near ? near / (near + world_rolloff * s->rolloff * (far - near)) : 1.0f;
        pan = pan > 1 ? 1 : pan < -1 ? -1 : pan;
        l *= fade * (pan > 0 ? 1 - 0.8f * pan : 1); r *= fade * (pan < 0 ? 1 + 0.8f * pan : 1);
    }
    *left = l; *right = r;
}

static float sample(const Src *s, int frame, int channel) {
    int at = (frame * s->channels + (channel < s->channels ? channel : 0));
    if (s->bits == 8) return (s->buf->data[at] - 128) * 256.0f;
    int16_t v; memcpy(&v, s->buf->data + at * 2, 2);
    return v;
}

void audio_mix(int16_t *out, int frames, int out_rate) {
    static float mix[2 * 8192];
    if (frames > 8192) frames = 8192;
    memset(mix, 0, sizeof(float) * 2 * frames);
    pthread_mutex_lock(&lock);
    for (int n = 0; n < MAX_SOURCES; n++) {
        Src *s = sources[n];
        if (!s || !s->playing || !s->buf) continue;
        int total = s->buf->size / (s->channels * s->bits / 8);
        double step = (double)s->rate * s->pitch / out_rate;
        if (total <= 0 || !(step > 0) || step > 64) continue;
        float l, r; volumes(s, &l, &r);
        for (int i = 0; i < frames; i++) {
            if (s->frame >= total) {
                if (!s->loop) { s->playing = 0; s->frame = 0; break; }
                s->frame = fmod(s->frame, total);
            }
            int at = (int)s->frame;
            mix[2 * i] += sample(s, at, 0) * l;
            mix[2 * i + 1] += sample(s, at, 1) * r;
            s->frame += step;
        }
    }
    pthread_mutex_unlock(&lock);
    for (int i = 0; i < 2 * frames; i++)
        out[i] = mix[i] > 32767 ? 32767 : mix[i] < -32768 ? -32768 : (int16_t)mix[i];
}
