/* Minimal stand-in for <windows.h> on non-Windows targets: TYPES AND CONSTANTS ONLY.
   Win32 functions are deliberately not declared, so every real dependency shows up. */
#ifndef COMPAT_WINDOWS_H
#define COMPAT_WINDOWS_H
#include <stdint.h>
#include <stddef.h>
#include <wchar.h>
#include <time.h>
#include <stdarg.h>
#include <string.h>
#include "compat_crt.h"
#define __stdcall
#define __cdecl
#define __fastcall
#define WINAPI
#define CALLBACK
#define APIENTRY
#define PASCAL
#define FAR
#define NEAR
#define CONST const
#define __int64 long long
typedef int BOOL, INT, LONG, *PLONG, *LPLONG, *LPBOOL, *LPINT;
typedef unsigned int UINT, DWORD, ULONG, *PDWORD, *LPDWORD, *PULONG;
typedef unsigned short WORD, USHORT, *LPWORD;
typedef short SHORT;
typedef unsigned char BYTE, UCHAR, *LPBYTE, *PBYTE;
typedef char CHAR, *PSTR, *LPSTR;
typedef const char *PCSTR, *LPCSTR;
typedef wchar_t WCHAR, *LPWSTR; typedef const wchar_t *LPCWSTR;
typedef float FLOAT;
typedef void VOID, *PVOID, *LPVOID, *HANDLE; typedef const void *LPCVOID;
typedef long long LONGLONG; typedef unsigned long long ULONGLONG, DWORDLONG;
typedef uintptr_t UINT_PTR, ULONG_PTR, DWORD_PTR, WPARAM; typedef intptr_t INT_PTR, LONG_PTR, LPARAM, LRESULT;
typedef size_t SIZE_T;
typedef LONG HRESULT;
typedef WORD ATOM; typedef DWORD COLORREF, LCID, REGSAM;
#define DECLARE_HANDLE(n) typedef struct n##__ *n
DECLARE_HANDLE(HWND); DECLARE_HANDLE(HINSTANCE); DECLARE_HANDLE(HDC); DECLARE_HANDLE(HMENU);
DECLARE_HANDLE(HICON); DECLARE_HANDLE(HBRUSH); DECLARE_HANDLE(HFONT); DECLARE_HANDLE(HBITMAP);
DECLARE_HANDLE(HPALETTE); DECLARE_HANDLE(HKEY); DECLARE_HANDLE(HMONITOR); DECLARE_HANDLE(HRGN);
DECLARE_HANDLE(HGDIOBJ_); DECLARE_HANDLE(HACCEL);
typedef HINSTANCE HMODULE; typedef HICON HCURSOR; typedef void *HGDIOBJ, *HGLOBAL;
typedef LRESULT (*WNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef int (*FARPROC)(void);
typedef struct { uint32_t Data1; uint16_t Data2, Data3; uint8_t Data4[8]; } GUID, IID, CLSID, *LPGUID, *LPIID;
typedef const GUID *REFGUID, *REFIID, *REFCLSID, *LPCGUID;
typedef struct { LONG left, top, right, bottom; } RECT, *LPRECT, *PRECT; typedef const RECT *LPCRECT;
typedef struct { LONG x, y; } POINT, *LPPOINT;
typedef struct { LONG cx, cy; } SIZE, *LPSIZE;
typedef struct { BYTE peRed, peGreen, peBlue, peFlags; } PALETTEENTRY, *LPPALETTEENTRY;
typedef struct { DWORD dwLowDateTime, dwHighDateTime; } FILETIME, *LPFILETIME;
typedef struct { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; } MSG, *LPMSG;
typedef struct { DWORD nCount; char Buffer[1]; } RGNDATA, *LPRGNDATA;
typedef union { struct { DWORD LowPart; LONG HighPart; }; LONGLONG QuadPart; } LARGE_INTEGER;
#define MAX_PATH 260
#define TRUE 1
#define FALSE 0
#define S_OK 0
#define SUCCEEDED(hr) ((HRESULT)(hr) >= 0)
#define FAILED(hr) ((HRESULT)(hr) < 0)
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
#define LOWORD(v) ((WORD)(v))
#define HIWORD(v) ((WORD)(((DWORD)(v)) >> 16))
typedef struct IUnknown IUnknown, *LPUNKNOWN;
typedef LONG LSTATUS;
typedef struct __attribute__((packed)) { WORD bfType; DWORD bfSize; WORD bfReserved1, bfReserved2; DWORD bfOffBits; } BITMAPFILEHEADER;
typedef struct { DWORD biSize; LONG biWidth, biHeight; WORD biPlanes, biBitCount; DWORD biCompression, biSizeImage; LONG biXPelsPerMeter, biYPelsPerMeter; DWORD biClrUsed, biClrImportant; } BITMAPINFOHEADER;
#define E_FAIL ((HRESULT)0x80004005)
#endif
#ifndef COMPAT_WIN_EXTRA
#define COMPAT_WIN_EXTRA
#define VK_LEFT 0x25
#define VK_UP 0x26
#define VK_RIGHT 0x27
#define VK_DOWN 0x28
#endif
#ifndef COMPAT_CS
#define COMPAT_CS
/* Win32 layout on a 32-bit target: six 4-byte fields */
typedef struct { void *DebugInfo; LONG LockCount, RecursionCount; HANDLE OwningThread, LockSemaphore; ULONG_PTR SpinCount; } CRITICAL_SECTION, *LPCRITICAL_SECTION;
#endif
#include "win32_api.h"
