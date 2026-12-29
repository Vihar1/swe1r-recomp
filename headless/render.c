/* A small software stand-in for the Direct3D parts of std3D: enough to see what the game draws.
   No filtering, fog, specular or per-state blend modes. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <windows.h>
#include "types.h"
#include "globals.h"
#include "gpu.h"
#include "input.h"

#define W 640
#define H 480
static uint8_t fb[H][W][3];
static float zb[H][W];
static long triangles;
typedef GpuTex Tex;
const GpuBackend *gpu_backend;
float port_widescreen = 1.0f;
static int drawn; /* anything since the last flip? */

static unsigned chan(uint32_t v, int bits, int shift) {
    if (bits <= 0) return 255;
    unsigned max = (1u << bits) - 1;
    return ((v >> shift) & max) * 255 / max;
}

void std3D_GetTextureFormat(StdColorFormatType, ColorInfo *, int *, LPDDCOLORKEY *);
static void decode(Tex *x);
void std3D_GetTextureFormat(StdColorFormatType, ColorInfo *, int *, LPDDCOLORKEY *);

void std3D_AllocSystemTexture(tSystemTexture *t, tVBuffer **buf, unsigned levels, StdColorFormatType format) {
    memset(t, 0, sizeof *t);
    tVBuffer *b = buf[0];
    int w = b->rasterInfo.width, h = b->rasterInfo.height;
    if (w <= 0 || h <= 0 || b->rasterInfo.colorInfo.bpp != 16 || !b->pPixels) return;
    Tex *x = malloc(sizeof *x);
    x->w = w; x->h = h; x->gpu_id = 0; x->format = format;
    x->raw = malloc((size_t)w * h * 2); x->rgba = malloc((size_t)w * h * 4);
    for (int y = 0; y < h; y++)
        memcpy(x->raw + y * w, (const uint8_t *)b->pPixels + y * b->rasterInfo.rowSize, w * 2);
    decode(x);
    t->pD3DSrcTexture = (void *)x;
    t->textureSize = w * h * 2;
}
/* like the Direct3D path: raw texels are read in the DEVICE format, not the buffer's label */
static void decode(Tex *x) {
    ColorInfo c; int has_key; LPDDCOLORKEY key;
    std3D_GetTextureFormat((StdColorFormatType)x->format, &c, &has_key, &key);
    for (int i = 0; i < x->w * x->h; i++) {
        uint32_t v = x->raw[i];
        uint8_t *o = x->rgba + i * 4;
        o[0] = chan(v, c.redBPP, c.redPosShift);
        o[1] = chan(v, c.greenBPP, c.greenPosShift);
        o[2] = chan(v, c.blueBPP, c.bluePosShift);
        o[3] = chan(v, c.alphaBPP, c.alphaPosShift);
    }
    x->gpu_id = 0; /* upload again */
}

/* The game edits textures after loading them: it removes the transparency of solid surfaces and
   inverts the alpha of shadows, through these DirectDraw calls (see rdMaterial.c). */
int IDirect3DTexture2_QueryInterface(Tex *tex, const void *iid, void **surface) { *surface = tex; return 0; }
int IDirectDrawSurface4_Lock(Tex *x, void *rect, DDSURFACEDESC2 *desc, int flags, void *event) {
    if (!x) return -1;
    desc->dwFlags |= DDSD_PITCH;
    desc->dwWidth = x->w; desc->dwHeight = x->h;
    desc->lPitch = x->w * 2;
    desc->lpSurface = x->raw;
    return 0;
}
int IDirectDrawSurface4_Unlock(Tex *x, void *rect) { if (x) decode(x); return 0; }

void std3D_AddToTextureCache(tSystemTexture *t, StdColorFormatType format) { t->pD3DCachedTex = t->pD3DSrcTexture; }

static uint8_t background[3], fog_rgb[3];
static void clear(void) {
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) memcpy(fb[y][x], background, 3);
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) zb[y][x] = 0.0f;
}
void std3D_StartScene(void) {}

static void triangle(const Tex *t, int state, const D3DTLVERTEX *a, const D3DTLVERTEX *b, const D3DTLVERTEX *c) {
    float area = (b->sx - a->sx) * (c->sy - a->sy) - (b->sy - a->sy) * (c->sx - a->sx);
    if (area == 0 || !isfinite(area)) return;
    int x0 = fmaxf(0, floorf(fminf(a->sx, fminf(b->sx, c->sx)))), x1 = fminf(W - 1, ceilf(fmaxf(a->sx, fmaxf(b->sx, c->sx))));
    int y0 = fmaxf(0, floorf(fminf(a->sy, fminf(b->sy, c->sy)))), y1 = fminf(H - 1, ceilf(fmaxf(a->sy, fmaxf(b->sy, c->sy))));
    const D3DTLVERTEX *v[3] = { a, b, c };
    triangles++;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            float px = x + 0.5f, py = y + 0.5f, l[3];
            l[0] = ((b->sx - px) * (c->sy - py) - (b->sy - py) * (c->sx - px)) / area;
            l[1] = ((c->sx - px) * (a->sy - py) - (c->sy - py) * (a->sx - px)) / area;
            l[2] = 1.0f - l[0] - l[1];
            if (l[0] < 0 || l[1] < 0 || l[2] < 0) continue;
            float w = 0, u = 0, tv = 0, col[4] = { 0 };
            for (int k = 0; k < 3; k++) {
                float q = l[k] * v[k]->rhw;
                w += q; u += q * v[k]->tu; tv += q * v[k]->tv;
                for (int j = 0; j < 4; j++) col[j] += l[k] * ((v[k]->color >> (j == 3 ? 24 : 16 - 8 * j)) & 255);
            }
            if (w <= 0 || w < zb[y][x]) continue; /* larger 1/w is nearer */
            if (t) {
                int tx = (int)floorf(u / w * t->w) % t->w, ty = (int)floorf(tv / w * t->h) % t->h;
                if (tx < 0) tx += t->w;
                if (ty < 0) ty += t->h;
                if (state & STD3D_RS_TEX_CLAMP_U) tx = (int)fminf(t->w - 1, fmaxf(0, u / w * t->w));
                if (state & STD3D_RS_TEX_CLAMP_V) ty = (int)fminf(t->h - 1, fmaxf(0, tv / w * t->h));
                const uint8_t *s = t->rgba + (ty * t->w + tx) * 4;
                for (int j = 0; j < 4; j++) col[j] = col[j] * s[j] / 255.0f;
            }
            float alpha = col[3] / 255.0f;
            if (alpha <= 0.01f) continue;
            for (int j = 0; j < 3; j++) fb[y][x][j] = col[j] * alpha + fb[y][x][j] * (1 - alpha);
            if (alpha > 0.9f && !(state & STD3D_RS_ZWRITE_DISABLED)) zb[y][x] = w;
        }
}
/* The sky color of the current track. */
int stdDisplay_BackBufferFill(uint8_t r, uint8_t g, uint8_t b, void *rect) {
    background[0] = r; background[1] = g; background[2] = b;
    if (gpu_backend) gpu_backend->background(r, g, b);
    if (!drawn) { if (gpu_backend) return 0; clear(); }
    return 0;
}
/* Pop-in: objects are culled at the far plane, but the fog is already solid well before it, so each
   new object used to appear as a pale silhouette against the blue sky. From where the fog is full to
   the far plane, scenery now fades from see-through to solid. */
static float fade_near, fade_far;
/* Claim per-vertex fog: the game then puts each vertex's fog amount in its specular alpha. */
int Direct3d_SetFogMode(void) { return 1; }
void Direct3d_ConfigFog(float r, float g, float b, float near_, float far_) {
    float c[3] = { r, g, b };
    for (int i = 0; i < 3; i++) fog_rgb[i] = c[i] <= 0 ? 0 : c[i] >= 1 ? 255 : (uint8_t)(c[i] * 255.0f);
    fade_near = far_; /* where the fog becomes solid */
    fade_far = rdCamera_pCurCamera && rdCamera_pCurCamera->pClipFrustum ? rdCamera_pCurCamera->pClipFrustum->zFar : 0;
}

/* Widescreen: how far (in 640-wide units) a part of the race display moves to reach its own side of
   the screen. Engine status sits bottom left; map and speedometer sit on the right. The corners also
   hold menu buttons, so this applies only while driving, or paused straight from driving. */
static int race_on_screen(void) {
    static int racing;
    racing = input_driving() || (racing && pauseState != 0);
    return racing;
}
static float hud_shift(float lo_x, float lo_y, float hi_x, float hi_y) {
    float margin = 320.0f * (port_widescreen - 1.0f);
    if (lo_x >= 50 && hi_x <= 165 && lo_y >= 340 && hi_y <= 455) return -margin;
    if (lo_x >= 440 && hi_x <= 610 && lo_y >= 112 && hi_y <= 455) return margin;
    return 0;
}

void std3D_DrawRenderList(LPDIRECT3DTEXTURE2 tex, Std3DRenderState state, LPD3DTLVERTEX v, int nv, LPWORD idx, int ni) {
    drawn = 1;
    Tex *t = (Tex *)tex;
    /* only fogged scenery that writes depth: the sky is drawn first without it, and fades go over it */
    static D3DTLVERTEX faded[4096];
    if ((state & STD3D_RS_FOG_ENABLED) && d3d_FogEnabled && !(state & STD3D_RS_ZWRITE_DISABLED) && fade_far > fade_near && nv <= 4096) {
        int any = 0;
        for (int i = 0; i < nv && !any; i++) any = v[i].rhw > 0 && v[i].rhw * fade_near < 1.0f && v[i].sz > 0;
        if (any) {
            for (int i = 0; i < nv; i++) {
                faded[i] = v[i];
                if (!(v[i].rhw > 0)) continue;
                float solid = (fade_far - 1.0f / v[i].rhw) / (fade_far - fade_near);
                if (solid >= 1.0f) continue;
                if (solid < 0) solid = 0;
                faded[i].color = (v[i].color & 0xffffff) | (uint32_t)((v[i].color >> 24) * solid) << 24;
            }
            v = faded;
        }
    }
    if (gpu_backend) {
        /* 2D elements sit at one depth with sz 0; anything in the 3D world does not */
        int flat = 1, spans = 0;
        for (int i = 0; i < ni && flat; i++)
            flat = v[idx[i]].sz == 0 && v[idx[i]].rhw == v[idx[0]].rhw;
        /* plain rectangles over the whole width must cover the sides too: screen fades, and in a race
           the blue bar behind lap, time and position */
        if (flat && (!t || (race_on_screen() && t->w == 16 && t->h == 16))) {
            float lo = 1e9f, hi = -1e9f;
            for (int i = 0; i < ni; i++) { float x = v[idx[i]].sx; lo = x < lo ? x : lo; hi = x > hi ? x : hi; }
            spans = lo <= 1.0f && hi >= 638.0f;
        }
        D3DTLVERTEX moved[64];
        if (flat && !spans && race_on_screen() && port_widescreen > 1.0f && nv <= 64 && ni > 0) {
            float lx = 1e9f, ly = 1e9f, hx = -1e9f, hy = -1e9f;
            for (int i = 0; i < ni; i++) {
                const D3DTLVERTEX *p = &v[idx[i]];
                lx = p->sx < lx ? p->sx : lx; hx = p->sx > hx ? p->sx : hx;
                ly = p->sy < ly ? p->sy : ly; hy = p->sy > hy ? p->sy : hy;
            }
            float shift = hud_shift(lx, ly, hx, hy);
            if (shift != 0) {
                for (int i = 0; i < nv; i++) { moved[i] = v[i]; moved[i].sx += shift; }
                v = moved;
            }
        }
        gpu_backend->draw(t, !!(state & STD3D_RS_TEX_CLAMP_U), !!(state & STD3D_RS_TEX_CLAMP_V),
                          !(state & STD3D_RS_ZWRITE_DISABLED), v, idx, ni,
                          (state & STD3D_RS_FOG_ENABLED) && d3d_FogEnabled ? fog_rgb : NULL, flat && !spans);
        return;
    }
    for (int i = 0; i + 2 < ni; i += 3) triangle(t, state, &v[idx[i]], &v[idx[i + 1]], &v[idx[i + 2]]);
}
/* Headless default: save every 50th frame. The Android app replaces this. */
__attribute__((weak)) void platform_present(const uint8_t *rgb, int w, int h) {
    static int frame;
    if (frame++ % 50) return;
    char name[32]; snprintf(name, sizeof name, "frame%03d.ppm", frame - 1);
    FILE *f = fopen(name, "wb"); if (!f) return;
    fprintf(f, "P6\n%d %d\n255\n", w, h); fwrite(rgb, 3, (size_t)w * h, f); fclose(f);
    printf("saved %s, %ld triangles so far\n", name, triangles);
}
/* The game opens and closes several "scenes" in one frame, so a scene's end shows nothing. */
void std3D_EndScene(void) {}

/* The real end of a frame (the DirectDraw flip). */
int stdDisplay_Update(void) {
    if (!drawn) return 0; /* loading code flips without drawing: keep the last picture */
    drawn = 0;
    if (gpu_backend) { gpu_backend->present(); return 0; }
    platform_present(&fb[0][0][0], W, H);
    clear();
    return 0;
}

/* the 16-bit formats a Direct3D card of the time offered; the game writes texels to match */
void std3D_GetTextureFormat(StdColorFormatType type, ColorInfo *out, int *has_key, LPDDCOLORKEY *key) {
    ColorInfo c = { 0 };
    c.colorMode = type == STDCOLOR_FORMAT_RGB ? T_STDCOLOR_RGB : T_STDCOLOR_RGBA;
    c.bpp = 16;
    if (type == STDCOLOR_FORMAT_RGB) {                  /* RGB565 */
        c.redBPP = 5; c.greenBPP = 6; c.blueBPP = 5; c.redPosShift = 11; c.greenPosShift = 5;
    } else if (type == STDCOLOR_FORMAT_RGBA_1BIT_ALPHA) { /* ARGB1555 */
        c.redBPP = c.greenBPP = c.blueBPP = 5; c.redPosShift = 10; c.greenPosShift = 5; c.alphaBPP = 1; c.alphaPosShift = 15;
    } else {                                            /* ARGB4444 */
        c.redBPP = c.greenBPP = c.blueBPP = c.alphaBPP = 4; c.redPosShift = 8; c.greenPosShift = 4; c.alphaPosShift = 12;
    }
    *out = c; *has_key = 0; *key = NULL;
}
