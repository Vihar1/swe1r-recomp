/* The game's CRT wrappers, backed by the C library. Wide strings are 2 bytes per character. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>
#include <strings.h>
#include <dirent.h>
typedef uint16_t w16;
void *c_malloc(size_t n) { return malloc(n); }
void c_free(void *p) { free(p); }
void *c_realloc(void *p, size_t n) { return realloc(p, n); }
void *c_memcpy(void *d, const void *s, size_t n) { return memcpy(d, s, n); }
char *c_strncpy(char *d, const char *s, size_t n) { return strncpy(d, s, n); }
int c_rand(void) { return rand() & 0x7fff; } /* MSVC range; NOT the same sequence */
void c_exit(int c) { exit(c); }
/* The game uses Windows paths: translate backslashes and match each component ignoring case. */
static int find_path(const char *in, char *out, size_t cap) {
    char tmp[1024]; snprintf(tmp, sizeof tmp, "%s", in);
    for (char *p = tmp; *p; p++) if (*p == '\\') *p = '/';
    snprintf(out, cap, "%s", tmp[0] == '/' ? "/" : ".");
    for (char *part = strtok(tmp, "/"); part; part = strtok(NULL, "/")) {
        if (!strcmp(part, ".")) continue;
        DIR *d = opendir(out); if (!d) return 0;
        struct dirent *e; while ((e = readdir(d)) && strcasecmp(e->d_name, part)) {}
        if (e) { size_t n = strlen(out); snprintf(out + n, cap - n, "/%s", e->d_name); }
        closedir(d); if (!e) return 0;
    }
    return 1;
}
FILE *c_fopen(const char *p, const char *m) {
    char real[1024];
    FILE *f = fopen(find_path(p, real, sizeof real) ? real : p, m);
    if (!f) fprintf(stderr, "missing file: %s\n", p);
    return f;
}
int c_fclose(FILE *f) { return fclose(f); }
size_t c_fread(void *p, size_t s, size_t n, FILE *f) { return fread(p, s, n, f); }
size_t c_fwrite(const void *p, size_t s, size_t n, FILE *f) { return fwrite(p, s, n, f); }
int c_fseek(FILE *f, long o, int w) { return fseek(f, o, w); }
long c_ftell(FILE *f) { return ftell(f); }
char *c_fgets(char *s, int n, FILE *f) { return fgets(s, n, f); }
int c_sprintf(char *d, const char *fmt, ...) { va_list a; va_start(a, fmt); int r = vsprintf(d, fmt, a); va_end(a); return r; }
size_t c_wcslen(const w16 *s) { size_t n = 0; while (s[n]) n++; return n; }
w16 *c_wcsncpy(w16 *d, const w16 *s, size_t n) { size_t i = 0; for (; i < n && s[i]; i++) d[i] = s[i]; for (; i < n; i++) d[i] = 0; return d; }
