/* A front end with a GPU plugs in here; without one, render.c rasterizes in software. */
#include <stdint.h>
typedef struct GpuTex { int w, h; uint8_t *rgba; unsigned gpu_id; struct GpuTex *shadow; } GpuTex; /* shadow: see render.c */
typedef struct {
    /* vertices are D3DTLVERTEX: sx, sy, sz, rhw, ARGB color, specular, tu, tv (32 bytes) */
    void (*draw)(GpuTex *tex, int clamp_u, int clamp_v, int zwrite, const void *verts, const uint16_t *idx, int ni,
                 const uint8_t *fog); /* fog color, or NULL; vertex specular alpha is the fog amount */
    void (*background)(uint8_t r, uint8_t g, uint8_t b); /* color of the empty screen */
    void (*present)(void); /* show the finished frame, then clear color and depth */
} GpuBackend;
extern const GpuBackend *gpu_backend;
