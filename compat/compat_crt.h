/* Portable equivalents of small MSVC/Win32 helpers used by game code. */
#ifndef COMPAT_CRT_H
#define COMPAT_CRT_H
#include <ctype.h>
#include <stdio.h>
#include <strings.h>
#include <time.h>
#include <stdint.h>
#define _strcmpi strcasecmp
#define strcmpi strcasecmp
#define _snprintf snprintf   /* differs from MSVC on truncation: always terminates */
#define _vsnprintf vsnprintf
static inline char *strlwr(char *s) { for (char *p = s; *p; p++) *p = tolower((unsigned char)*p); return s; }
static inline char *strupr(char *s) { for (char *p = s; *p; p++) *p = toupper((unsigned char)*p); return s; }
static inline uint32_t timeGetTime(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint32_t)(t.tv_sec * 1000u + t.tv_nsec / 1000000); }
#define ARRAYSIZE(a) (sizeof(a) / sizeof((a)[0]))
#define BI_RGB 0
/* game code that calls fopen directly (racer saves) uses Windows paths too */
FILE *c_fopen(const char *path, const char *mode);
#define fopen c_fopen
#endif
