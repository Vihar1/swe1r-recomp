/* System-memory image buffers (the non-DirectDraw path of stdDisplay.c), enough to load textures. */
#include <windows.h>
#include "types.h"
#include "globals.h"

tVBuffer *stdDisplay_VBufferNew(tRasterInfo *fmt, int create_surface, int video_memory) {
    tVBuffer *b = stdPlatform_hostServices_ptr->alloc(sizeof(tVBuffer));
    if (!b) return NULL;
    *b = (tVBuffer){ 0 };
    b->rasterInfo = *fmt;
    int bpp = fmt->colorInfo.bpp / 8;
    b->rasterInfo.rowSize = fmt->width * bpp;
    b->rasterInfo.rowWidth = fmt->width;
    b->rasterInfo.size = fmt->width * fmt->height * bpp;
    b->pPixels = stdPlatform_hostServices_ptr->alloc(b->rasterInfo.size);
    if (!b->pPixels) return NULL;
    b->lockSurfRefCount = 1;
    return b;
}
int stdDisplay_VBufferLock(tVBuffer *b) { b->lockSurfRefCount++; return 1; }
int stdDisplay_VBufferUnlock(tVBuffer *b) { if (b->lockSurfRefCount) b->lockSurfRefCount--; return 1; }
void stdDisplay_VBufferFree(tVBuffer *b) {
    if (b->pPixels) stdPlatform_hostServices_ptr->free(b->pPixels);
    stdPlatform_hostServices_ptr->free(b);
}
StdColorFormatType std3D_GetColorFormatType(ColorInfo *f) {
    if (f->alphaBPP == 0) return STDCOLOR_FORMAT_RGB;
    return f->alphaBPP != 1 ? STDCOLOR_FORMAT_RGBA : STDCOLOR_FORMAT_RGBA_1BIT_ALPHA;
}

#include <stdlib.h>
/* one imaginary adapter with one 640x480x16 mode and one 3D device */
StdDisplayEnvironment *std3D_BuildDisplayEnvironment(void) {
    StdDisplayEnvironment *e = calloc(1, sizeof *e);
    StdDisplayInfo *i = calloc(1, sizeof *i);
    StdVideoMode *m = calloc(1, sizeof *m);
    m->aspectRatio = 1.0f;
    m->rasterInfo.width = 640; m->rasterInfo.height = 480;
    m->rasterInfo.colorInfo.colorMode = T_STDCOLOR_RGB; m->rasterInfo.colorInfo.bpp = 16;
    i->numModes = 1; i->aModes = m;
    i->numDevices = 1; i->aDevices = calloc(1, sizeof *i->aDevices);
    e->numInfos = 1; e->aDisplayInfos = i;
    return e;
}

/* a display that always opens */
static StdVideoMode headless_mode(void) {
    StdVideoMode m = { 0 };
    m.aspectRatio = 1.0f; m.rasterInfo.width = 640; m.rasterInfo.height = 480; m.rasterInfo.rowSize = 1280; m.rasterInfo.rowWidth = 640;
    m.rasterInfo.colorInfo.colorMode = T_STDCOLOR_RGB; m.rasterInfo.colorInfo.bpp = 16;
    return m;
}
int stdDisplay_Startup(void) { return 1; }
int stdDisplay_Open(int device) { return 1; }
int stdDisplay_SetMode(int mode, int windowed) { /* the engine sizes its canvas from the back buffer */
    stdDisplay_g_backBuffer.rasterInfo = headless_mode().rasterInfo; stdDisplay_g_frontBuffer.rasterInfo = headless_mode().rasterInfo;
    stdDisplay_g_backBuffer.pVSurface.ddSurfDesc.dwWidth = 640; stdDisplay_g_backBuffer.pVSurface.ddSurfDesc.dwHeight = 480; return 1; }
int stdDisplay_CopyCurrentVideoMode(StdVideoMode *out) { *out = headless_mode(); return 0; }
int std3D_Startup(void) { return 1; }
int std3D_GetDeviceCaps(void) { return 1; }
int std3D_Open(int device) { return 1; }

/* an empty 16-bit depth buffer: there is no renderer to fill it */
static uint16_t headless_depth[640 * 480];
void DirectDraw_LockZBuffer(uint32_t *bytes, LONG *pitch, LPVOID *data, float *z_near, float *z_far) {
    *bytes = 2; *pitch = 640 * 2; *data = headless_depth; *z_near = 1.0f; *z_far = 10000.0f;
}
void DirectDraw_UnlockZBuffer(void) {}
