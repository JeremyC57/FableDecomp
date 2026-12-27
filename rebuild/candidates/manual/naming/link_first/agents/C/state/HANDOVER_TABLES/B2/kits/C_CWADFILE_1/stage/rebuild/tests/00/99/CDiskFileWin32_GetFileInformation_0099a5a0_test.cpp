// Behaviour test for 0x0099A5A0: CDiskFileWin32::GetFileInformation() -- return the open file's creation / last-access / last-write times and read-only flag (all zero when the handle query fails)
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#define FABLE_RETAIL_CDATEANDTIME_INITIALISE_FILETIME
#define FABLE_RETAIL_WIN32_FILETIME
#include "engine/Win32Types.h"
#include "engine/CFileInformation.h"
class CDiskFileWin32 { public: virtual CFileInformation GetFileInformation(); };
#include "engine/CDateAndTime.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
extern "C" { __declspec(dllimport) void* __stdcall CreateFileA(const char*, unsigned long, unsigned long, void*, unsigned long, unsigned long, void*); __declspec(dllimport) int __stdcall CloseHandle(void*); __declspec(dllimport) int __stdcall DeleteFileA(const char*);
__declspec(dllimport) int __stdcall SetFileAttributesA(const char*, unsigned long); __declspec(dllimport) int __stdcall SetFileTime(void*, const _FILETIME*, const _FILETIME*, const _FILETIME*); __declspec(dllimport) int __stdcall GetFileTime(void*, _FILETIME*, _FILETIME*, _FILETIME*); }
static void Ask(char* file, long* result) { CFileInformation answer = ((CDiskFileWin32*)file)->CDiskFileWin32::GetFileInformation(); memcpy(result, &answer, 88); }
// Stand-ins.
CDateAndTime::CDateAndTime() { Year = 7; Month = Day = Hour = Minute = Second = Millisecond = 7; Log("Time", this); }
void CDateAndTime::Initialise(const _FILETIME& time) { memcpy(&Year, &time, 8); strcat(g_log, "Set "); }

static void Test()
{
    char* memory = Memory(0xAB); new (memory) CFileInformation; EXPECT("Time0 Time1c Time38 "); for (int i = 0; i < 0x60; i += 4) CHECK(At<int>(memory, i) == (i < 0x54 ? 7 : (int)0xABABABAB));      // 0x0099A540
    const char* name = "0099a5a0.tmp"; DeleteFileA(name); void* handle = CreateFileA(name, 0xC0000000, 7, 0, 2, 0x80, 0); CHECK(handle != (void*)-1);
    static const _FILETIME created = { 0x10203040, 0x01C40000 }, opened = { 0x20304050, 0x01C50000 }, written = { 0x30405060, 0x01C60000 }; _FILETIME c, a, w; CHECK(SetFileTime(handle, &created, &opened, &written) && SetFileAttributesA(name, 1) && GetFileTime(handle, &c, &a, &w));
    char* file = Memory(0); At<void*>(file, 0x10) = handle; long result[24];
    memset(result, 0xCD, sizeof result); Ask(file, result); EXPECT("Time- Time- Time- Set Set Set ");                               // 0x0099A5A0
    CHECK(memcmp(result, &c, 8) == 0); CHECK(memcmp(result + 7, &a, 8) == 0); CHECK(memcmp(result + 14, &w, 8) == 0); CHECK(*(unsigned char*)(result + 21) == 1); CHECK(memcmp(&w, &written, 8) == 0);
    CloseHandle(handle); SetFileAttributesA(name, 0x80); handle = CreateFileA(name, 0x80000000, 0, 0, 3, 0x80, 0); At<void*>(file, 0x10) = handle; Ask(file, result); EXPECT("Time- Time- Time- Set Set Set "); CHECK(*(unsigned char*)(result + 21) == 0);
    CloseHandle(handle); DeleteFileA(name); At<void*>(file, 0x10) = (void*)-1; memset(result, 0xCD, sizeof result); Ask(file, result);      // no file: three new times
    EXPECT("Time- Time- Time- Time- Time- Time- "); for (int i = 0; i < 21; ++i) CHECK(result[i] == 7); CHECK(*(unsigned char*)(result + 21) == 0);
}

int main()
{
    Test();
    printf(g_fails ? "0099a5a0_TEST FAIL\n" : "0099a5a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
