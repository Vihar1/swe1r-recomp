/* A front end with a GPU plugs in here; without one, render.c rasterizes in software. */
#include <stdint.h>
typedef struct GpuTex { int w, h; uint8_t *rgba; unsigned gpu_id; uint16_t *raw; int format; } GpuTex; /* raw: device texels */
typedef struct {
    /* flat = a 2D element, kept 4:3 in the middle of a wide screen.
       vertices are D3DTLVERTEX: sx, sy, sz, rhw, ARGB color, specular, tu, tv (32 bytes) */
    void (*draw)(GpuTex *tex, int clamp_u, int clamp_v, int zwrite, const void *verts, const uint16_t *idx, int ni,
                 const float *fog, /* NULL, or color r,g,b (0..1), then the view depths where fog starts and is solid */
                 int flat);
    void (*background)(uint8_t r, uint8_t g, uint8_t b); /* color of the empty screen */
    void (*present)(void); /* show the finished frame, then clear color and depth */
} GpuBackend;
extern const GpuBackend *gpu_backend;
extern float port_widescreen; /* screen width relative to 4:3, set by the front end */
