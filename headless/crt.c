/* The game's CRT wrappers, backed by the C library. Wide strings are 2 bytes per character. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>
#include <strings.h>
#include <dirent.h>
#include <sys/stat.h>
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
/* like find_path, but the last component may not exist yet (a file or folder being created) */
static void resolve_path(const char *p, char *out, size_t cap) {
    if (find_path(p, out, cap)) return;
    char dir[1024], parent[1024]; snprintf(dir, sizeof dir, "%s", p);
    for (char *c = dir; *c; c++) if (*c == '\\') *c = '/';
    size_t n = strlen(dir); while (n > 1 && dir[n - 1] == '/') dir[--n] = 0;
    char *slash = strrchr(dir, '/');
    if (!slash) { snprintf(out, cap, "%s", dir); return; }
    *slash = 0;
    if (find_path(dir, parent, sizeof parent)) snprintf(out, cap, "%s/%s", parent, slash + 1);
    else snprintf(out, cap, "%s/%s", dir, slash + 1);
}
FILE *c_fopen(const char *p, const char *m) {
    char real[1024];
    resolve_path(p, real, sizeof real);
    FILE *f = fopen(real, m);
    if (!f) fprintf(stderr, "missing file: %s\n", p);
    return f;
}
int stdFileUtil_MkDir(const char *p) {
    char real[1024];
    resolve_path(p, real, sizeof real);
    return mkdir(real, 0770) == 0;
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

/* stdFileUtil's directory search (General/stdFileUtil.c uses the Windows _findfirst family).
   The two structs mirror stdFileSearch and stdFileSearchResult in types.h. */
#include <stdlib.h>
typedef struct { int searchMode, isNotFirst; char path[128]; intptr_t handle; } FileSearch;
typedef struct { char fpath[256]; int field_100, is_subdirectory, time_write; } FileResult;

FileSearch *stdFileUtil_NewFind(const char *path, int mode, const char *ext) {
    FileSearch *s = calloc(1, sizeof *s);
    if (!s) return NULL;
    s->searchMode = mode;
    if (mode == 3) snprintf(s->path, sizeof s->path, "%s/*.%s", path, *ext == '.' ? ext + 1 : ext);
    else snprintf(s->path, sizeof s->path, "%s/*.*", path);
    return s;
}
int stdFileUtil_FindNext(FileSearch *s, FileResult *r) {
    if (!s) return 0;
    char dir[128], real[1024];
    snprintf(dir, sizeof dir, "%s", s->path);
    for (char *c = dir; *c; c++) if (*c == '\\') *c = '/';
    char *pattern = strrchr(dir, '/');
    *pattern++ = 0;
    const char *ext = strcmp(pattern, "*.*") ? pattern + 1 : NULL; /* ".sav" */
    if (!s->isNotFirst++ && find_path(dir, real, sizeof real)) s->handle = (intptr_t)opendir(real);
    if (!s->handle) return 0;
    struct dirent *e;
    while ((e = readdir((DIR *)s->handle))) {
        size_t n = strlen(e->d_name), m = ext ? strlen(ext) : 0;
        if (ext && (n <= m || strcasecmp(e->d_name + n - m, ext))) continue;
        char full[1400]; struct stat st;
        find_path(dir, real, sizeof real);
        snprintf(full, sizeof full, "%s/%s", real, e->d_name);
        memset(r, 0, sizeof *r);
        snprintf(r->fpath, sizeof r->fpath, "%s", e->d_name);
        if (stat(full, &st) == 0) { r->is_subdirectory = S_ISDIR(st.st_mode) ? 0x10 : 0; r->time_write = (int)st.st_mtime; }
        return 1;
    }
    return 0;
}
void stdFileUtil_DisposeFind(FileSearch *s) {
    if (!s) return;
    if (s->handle) closedir((DIR *)s->handle);
    free(s);
}
void stdFileUtil_DeleteFile(const char *p) {
    char real[1024];
    if (find_path(p, real, sizeof real)) remove(real);
}
