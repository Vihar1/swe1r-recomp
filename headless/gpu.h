/* A front end with a GPU plugs in here; without one, render.c rasterizes in software. */
#include <stdint.h>
typedef struct { int w, h; uint8_t *rgba; unsigned gpu_id; } GpuTex;
typedef struct {
    /* vertices are D3DTLVERTEX: sx, sy, sz, rhw, ARGB color, specular, tu, tv (32 bytes) */
    void (*draw)(GpuTex *tex, int clamp_u, int clamp_v, int zwrite, const void *verts, const uint16_t *idx, int ni);
    void (*present)(void); /* show the finished frame, then clear color and depth */
} GpuBackend;
extern const GpuBackend *gpu_backend;
