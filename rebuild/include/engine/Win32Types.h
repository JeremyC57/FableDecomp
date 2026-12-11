#ifndef FABLE_ENGINE_WIN32_TYPES_H
#define FABLE_ENGINE_WIN32_TYPES_H
// Selected Platform SDK declarations (guiddef.h, windef.h, winnt.h, winbase.h) for retail models that hold or pass these types
// (the lane has no Platform SDK; <windows.h> hangs cl under Wine). Spellings and layouts are the SDK's own:
//   _GUID / GUID (guiddef.h, 16 bytes), _RTL_CRITICAL_SECTION / RTL_CRITICAL_SECTION (winnt.h, 0x18 bytes),
//   CRITICAL_SECTION = RTL_CRITICAL_SECTION (winbase.h), Enter/LeaveCriticalSection (kernel32 imports, winbase.h),
//   HWND (windef.h DECLARE_HANDLE; the same typedef as engine/Direct3D9Types.h, which may share the TU).
// Retail evidence: CVideoSys::CriticalSection +0x64 is passed to EnterCriticalSection (IAT 0x0143FE0C) and
// LeaveCriticalSection (IAT 0x0143FE10) by 0x006286F0 and to DeleteCriticalSection by CVideoSys::Close 0x00A3B380;
// Ego_r.pdb types it `_RTL_CRITICAL_SECTION` (CVideoSys, CSystemManager::CriticalSection +0x34).
// Shared by the FABLE_RETAIL_CSYSTEMMANAGER, FABLE_RETAIL_CVIDEOSYS and FABLE_RETAIL_CBASEVIDEORENDERER branches, which
// each defined their own copy before (one SDK type, one definition).
#include "rebuild_abi.h"

typedef struct _GUID {
    unsigned long  Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char  Data4[8];
} GUID;

struct HWND__; typedef HWND__* HWND;

#ifdef FABLE_RETAIL_WIN32_MINMAX
// Opt-in (audit h3c2b, row 0x00ADF960 CParticleSimulation::SatisfyDistanceConstraints): windef.h's min / max macros, the SDK text verbatim
// (VS .NET 2003 Platform SDK windef.h, under `#ifndef NOMINMAX`). Ego_d.pdb's line table shows a maximum whose argument is evaluated twice
// (lib_particle_simulation.cpp line 461, 71 debug bytes = the compare AND the selected arm both compute `dist - constraint.Distance`): a
// function-like macro, not std::max. In a C++ TU the toolchain offers only this one under the name `max` (the CRT's stdlib.h max is C-only;
// its __max has the same expansion). Include this header AFTER any STL header (the macro would capture std::max / std::min).
#ifndef NOMINMAX
#ifndef max
#define max(a,b)            (((a) > (b)) ? (a) : (b))
#endif
#ifndef min
#define min(a,b)            (((a) < (b)) ? (a) : (b))
#endif
#endif  /* NOMINMAX */
#endif
#ifdef FABLE_RETAIL_WIN32_FILETIME
// Opt-in (chunk 2013, row 0x00595CC1): winbase.h / winnt.h _FILETIME (8 bytes: dwLowDateTime, dwHighDateTime), the type Ego_r.pdb
// ?ToFileTime@CDateAndTime@@QBE?AU_FILETIME@@XZ returns and ?FormatDateTime@CXBConfig@@SIXABU_FILETIME@@PA_W1H@Z takes.
typedef struct _FILETIME {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
} FILETIME;
#endif

struct _RTL_CRITICAL_SECTION_DEBUG;
typedef struct _RTL_CRITICAL_SECTION {
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long          LockCount;
    long          RecursionCount;
    void*         OwningThread;
    void*         LockSemaphore;
    unsigned long SpinCount;
} RTL_CRITICAL_SECTION;
typedef RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* section);   // IAT 0x0143FE0C
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* section);   // IAT 0x0143FE10

FABLE_STATIC_ASSERT_AT(47, sizeof(GUID) == 0x10);
FABLE_STATIC_ASSERT_AT(48, sizeof(RTL_CRITICAL_SECTION) == 0x18);

#if defined(FABLE_RETAIL_WIN32_TICK_COUNT_PASS32) && !(defined(FABLE_RETAIL_WIN32_MOUSE) && (defined(FABLE_RETAIL_NONEXCLUSIVE_MOUSE_EVENT_PASS30) || defined(FABLE_RETAIL_KEYBOARD_MAINTAINED_TIME_PASS30)))
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
#endif
#ifdef FABLE_RETAIL_WIN32_MOUSE
// Platform SDK windef.h/winuser.h, original PDB tags and native IAT entries014403a8/01440304/01440338.
typedef struct tagPOINT {long x,y;} POINT;
typedef struct tagRECT {long left,top,right,bottom;} RECT;
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(POINT*);
#if defined(FABLE_RETAIL_NONEXCLUSIVE_MOUSE_EVENT_PASS30) || defined(FABLE_RETAIL_KEYBOARD_MAINTAINED_TIME_PASS30)
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
#endif
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(HWND,POINT*);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(HWND,RECT*);
#endif
#ifdef FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
// Platform SDK WinBase declarations. The leaf imports the Kernel32 overlapped file APIs.
struct _OVERLAPPED;
#ifndef INFINITE
#define INFINITE 0xffffffffUL
#endif
#ifndef TRUE
#define TRUE 1
#endif
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
extern "C" __declspec(dllimport) unsigned long __stdcall SleepEx(unsigned long, int);
typedef void (__stdcall* LPOVERLAPPED_COMPLETION_ROUTINE)(unsigned long, unsigned long, _OVERLAPPED*);
extern "C" __declspec(dllimport) int __stdcall ReadFileEx(void*, void*, unsigned long, _OVERLAPPED*, LPOVERLAPPED_COMPLETION_ROUTINE);
extern "C" __declspec(dllimport) int __stdcall WriteFileEx(void*, const void*, unsigned long, _OVERLAPPED*, LPOVERLAPPED_COMPLETION_ROUTINE);
#endif
#ifdef FABLE_RETAIL_FILE_INSTALLER_SHUTDOWN_PASS32
extern "C" __declspec(dllimport) int __stdcall TryEnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
#endif
#ifdef FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
// Platform SDK WinBase.h, FableWin CFileObject destructor and native kernel32 IAT.
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void*);
#endif
#ifdef FABLE_RETAIL_FILE_INSTALLER_PROCESS_READS
// Windows Platform SDK winnt.h and winbase.h, used by the installer file-copy and active-read paths.
#ifdef _MSC_VER
typedef unsigned __int64 ULONGLONG;
typedef __int64 LONGLONG;
#define FABLE_FILE_INSTALLER_IMPORT __declspec(dllimport)
#else
typedef unsigned long long ULONGLONG;
typedef long long LONGLONG;
#define FABLE_FILE_INSTALLER_IMPORT
#endif
typedef union _LARGE_INTEGER {
    struct { fable_u32 LowPart; fable_i32 HighPart; } u;
    LONGLONG QuadPart;
} LARGE_INTEGER;
extern "C" FABLE_FILE_INSTALLER_IMPORT void* FABLE_STDCALL CreateFileW(const wchar_t*, unsigned long, unsigned long, void*, unsigned long, unsigned long, void*);
extern "C" FABLE_FILE_INSTALLER_IMPORT int FABLE_STDCALL CloseHandle(void*);
extern "C" FABLE_FILE_INSTALLER_IMPORT int FABLE_STDCALL GetFileSizeEx(void*, LARGE_INTEGER*);
#undef FABLE_FILE_INSTALLER_IMPORT
#endif
#endif // FABLE_ENGINE_WIN32_TYPES_H
