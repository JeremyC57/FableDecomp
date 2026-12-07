// Behaviour test for CDiskFileWin32::GetPosition @ 0x0099ABD0 (links the row object): the cached Position is returned whatever
// the Win32 file pointer says, and the handle is only queried (SetFilePointer with FILE_CURRENT and a zero move).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDISKFILEWIN32
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
#include <cstdio>
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, unsigned long access, unsigned long share,
                                                            void* security, unsigned long creation, unsigned long flags, void* tmpl);
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void* file, long distance, long* distanceHigh,
                                                                        unsigned long moveMethod);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* h, const void* data, unsigned long n, unsigned long* written, void* ov);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* h);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char* name);
int main()
{
    void* h = CreateFileA("t0099abd0.tmp", 0xC0000000UL, 0, 0, 2 /*CREATE_ALWAYS*/, 0x80, 0);
    unsigned long w = 0; WriteFile(h, "0123456789", 10, &w, 0);
    SetFilePointer(h, 4, 0, 0 /*FILE_BEGIN*/);
    union { unsigned char raw[0x1c]; long align; } u;
    for (int i = 0; i < 0x1c; ++i) u.raw[i] = 0;
    *(long*)(u.raw + 0x08) = 0x12345678;                      // Position
    *(void**)(u.raw + 0x10) = h;                              // WinFileHandle
    const CDiskFileWin32* f = (const CDiskFileWin32*)u.raw;
    long r = f->CDiskFileWin32::GetPosition();
    unsigned long now = SetFilePointer(h, 0, 0, 1 /*FILE_CURRENT*/);
    *(void**)(u.raw + 0x10) = 0;                              // an invalid handle: the API result is discarded
    *(long*)(u.raw + 0x08) = 77;
    long r2 = f->CDiskFileWin32::GetPosition();
    CloseHandle(h); DeleteFileA("t0099abd0.tmp");
    if (r == 0x12345678 && now == 4 && r2 == 77) { std::printf("0099abd0_TEST PASS\n"); return 0; }
    std::printf("0099abd0_TEST FAIL %ld %lu %ld\n", r, now, r2); return 1;
}
