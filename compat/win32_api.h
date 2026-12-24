/* The Win32/DirectX calls the game code still makes. headless.c implements them for now;
   the SDL layer replaces them. Declarations are unprototyped on purpose (temporary). */
#ifndef COMPAT_WIN32_API_H
#define COMPAT_WIN32_API_H
#include <stdlib.h>
#define __MSABI_LONG(x) x
#include "win32_constants.h"
#define DUMMYUNIONNAME
#define DUMMYUNIONNAME1
#define DUMMYUNIONNAME2
#define DUMMYUNIONNAME3
#define DUMMYUNIONNAME4
#define DUMMYUNIONNAME5
#define DUMMYUNIONNAME6
#define DUMMYUNIONNAME7
#define DUMMYUNIONNAME8
typedef unsigned char byte;
typedef wchar_t OLECHAR;
typedef DWORD (*LPTHREAD_START_ROUTINE)(void *);
#define HKEY_LOCAL_MACHINE ((HKEY)(uintptr_t)0x80000002u)
#define W(n) int n()
W(MessageBoxA); W(ShowWindow); W(GetModuleHandleA); W(OutputDebugStringA); W(DebugBreak);
W(InitializeCriticalSection); W(EnterCriticalSection); W(LeaveCriticalSection);
W(CreateThread); W(ResumeThread); W(SuspendThread); W(TerminateThread); W(CreateEventA);
W(WaitForSingleObject); W(CloseHandle); W(CoUninitialize);
W(GetKeyNameTextA); W(MapVirtualKeyA); W(GetComputerNameA); W(StringFromGUID2);
W(IDirect3DTexture2_QueryInterface); W(IDirectDrawSurface4_Lock); W(IDirectDrawSurface4_Unlock);
W(IDirectPlayX_GetSessionDesc); W(IDirectPlayX_SetSessionDesc);
#undef W
#endif
