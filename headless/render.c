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

#define W 640
#define H 480
static uint8_t fb[H][W][3];
static float zb[H][W];
static long triangles;
typedef GpuTex Tex;
const GpuBackend *gpu_backend;
static int drawn; /* anything since the last flip? */

static unsigned chan(uint32_t v, int bits, int shift) {
    if (bits <= 0) return 255;
    unsigned max = (1u << bits) - 1;
    return ((v >> shift) & max) * 255 / max;
}

void std3D_GetTextureFormat(StdColorFormatType, ColorInfo *, int *, LPDDCOLORKEY *);
void std3D_AllocSystemTexture(tSystemTexture *t, tVBuffer **buf, unsigned levels, StdColorFormatType format) {
    memset(t, 0, sizeof *t);
    tVBuffer *b = buf[0];
    /* like the Direct3D path: raw texels are read in the DEVICE format, not the buffer's label */
    ColorInfo device; int has_key; LPDDCOLORKEY key;
    std3D_GetTextureFormat(format, &device, &has_key, &key);
    const ColorInfo *c = &device;
    int w = b->rasterInfo.width, h = b->rasterInfo.height, n = c->bpp / 8;
    if (w <= 0 || h <= 0 || n <= 0 || !b->pPixels) return;
    Tex *x = malloc(sizeof *x);
    x->w = w; x->h = h; x->gpu_id = 0; x->rgba = malloc((size_t)w * h * 4);
    for (int y = 0; y < h; y++)
        for (int i = 0; i < w; i++) {
            uint32_t v = 0;
            memcpy(&v, (const uint8_t *)b->pPixels + y * b->rasterInfo.rowSize + i * n, n);
            uint8_t *o = x->rgba + (y * w + i) * 4;
            o[0] = chan(v, c->redBPP, c->redPosShift);
            o[1] = chan(v, c->greenBPP, c->greenPosShift);
            o[2] = chan(v, c->blueBPP, c->bluePosShift);
            o[3] = chan(v, c->alphaBPP, c->alphaPosShift);
        }
    t->pD3DSrcTexture = (void *)x;
    t->textureSize = w * h * n;
}
void std3D_AddToTextureCache(tSystemTexture *t, StdColorFormatType format) { t->pD3DCachedTex = t->pD3DSrcTexture; }

static void clear(void) {
    memset(fb, 0, sizeof fb);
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
void std3D_DrawRenderList(LPDIRECT3DTEXTURE2 tex, Std3DRenderState state, LPD3DTLVERTEX v, int nv, LPWORD idx, int ni) {
    drawn = 1;
    if (gpu_backend) {
        gpu_backend->draw((Tex *)tex, !!(state & STD3D_RS_TEX_CLAMP_U), !!(state & STD3D_RS_TEX_CLAMP_V),
                          !(state & STD3D_RS_ZWRITE_DISABLED), v, idx, ni);
        return;
    }
    for (int i = 0; i + 2 < ni; i += 3) triangle((const Tex *)tex, state, &v[idx[i]], &v[idx[i + 1]], &v[idx[i + 2]]);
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
