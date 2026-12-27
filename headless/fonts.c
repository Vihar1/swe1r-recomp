/* High resolution font pages (made by android/hd_fonts.py), used by swrText_InitFonts if present. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define PAGE_BYTES (512 * 1024 / 2)

/* the front end can replace this: on Android the files are inside the APK */
size_t (*port_read_asset)(const char *name, void *out, size_t size);

void *port_hd_font(const char *name) {
    char path[64];
    snprintf(path, sizeof path, "fonts/%s.i4", name);
    void *data = malloc(PAGE_BYTES);
    if (!data) return NULL;
    size_t got = 0;
    if (port_read_asset) got = port_read_asset(path, data, PAGE_BYTES);
    else {
        FILE *f = fopen(path, "rb");
        if (f) { got = fread(data, 1, PAGE_BYTES, f); fclose(f); }
    }
    if (got != PAGE_BYTES) { free(data); return NULL; }
    return data;
}
