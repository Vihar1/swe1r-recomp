/* Loads every spline, model and sprite from the game's data blocks with the game's own loaders. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "types.h"
#include "globals.h"
#include "swr.h"
#include "Swr/swrLoader.h"
#include "Swr/swrAssetBuffer.h"
#include "Swr/swrModel.h"
#include "Swr/swrSpline.h"
#include "Swr/swrSprite.h"
#include "stdPlatform.h"
#include "Engine/rdroid.h"

#define BUFSZ (32u << 20)
static uint32_t count(const char *p) { FILE *f = fopen(p, "rb"); uint32_t n = 0; if (!f || fread(&n, 4, 1, f) != 1) exit(2); fclose(f); return __builtin_bswap32(n); }
static char *mem;
static void reset(void) { assetBufferIndex = 1; (&assetBuffer)[0] = mem; (&assetBuffer)[1] = mem; assetBufferEnd = mem + BUFSZ; assetBufferOverflow = 0; }

int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0);
    mem = calloc(1, BUFSZ + 4096);
    stdPlatform_InitServices(&stdPlatform_hostServices);
    rdStartup(&stdPlatform_hostServices);
    stdPlatform_hostServices_ptr = &stdPlatform_hostServices;  /* normally done by stdStartup (std.c, not built yet) */
    const char *what = argc > 1 ? argv[1] : "spline";
    int first = argc > 2 ? atoi(argv[2]) : 0, ok = 0, fail = 0, n;
    char path[64]; snprintf(path, sizeof path, "data/lev01/out_%sblock.bin", what); n = count(path);
    for (int i = first; i < n; i++) {
        reset(); int good = 0;
        printf("\r%s %d ", what, i);
        if (!strcmp(what, "spline")) { unsigned short *s = NULL; swrSpline_LoadSpline(i, &s); good = s != NULL; }
        else if (!strcmp(what, "model")) good = swrModel_LoadFromId((MODELID)i) != NULL;
        else good = swrSprite_LoadTexture(i) != NULL;
        good ? ok++ : fail++;
    }
    printf("\n%s: %d loaded, %d returned nothing, of %d\n", what, ok, fail, n - first);
    return 0;
}
