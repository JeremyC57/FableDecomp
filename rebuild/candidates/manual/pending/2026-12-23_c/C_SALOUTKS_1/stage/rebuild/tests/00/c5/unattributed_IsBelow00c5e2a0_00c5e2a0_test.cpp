// Behaviour test for 0x00C5E2A0: CSalOutputKS::FrameIsReady()
// It links the row's own object. Expected from the code of Fable.exe: true when the count at +24h is below the number of frames at +20h, both without sign.
typedef void* HANDLE; typedef unsigned long DWORD;
struct GUID { unsigned long Data1; unsigned short Data2, Data3; unsigned char Data4[8]; };
extern "C" {
__declspec(dllimport) int __stdcall GetHandleInformation(HANDLE, DWORD*);
__declspec(dllimport) int __stdcall CloseHandle(HANDLE);
__declspec(dllimport) HANDLE __stdcall CreateEventA(void*, int, int, const char*);
}
#pragma comment(lib, "kernel32.lib")
#include <stdio.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static bool IsOpen(HANDLE h) { DWORD flags; return GetHandleInformation(h, &flags) != 0; }
extern "C" unsigned int __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?FrameIsReady@CSalOutputKS@@UAE_NXZ")
int main()
{
    static const unsigned int value[] = { 0, 1, 2, 3, 0x7FFFFFFF, 0x80000000, 0x80000001, 0xFFFFFFFE, 0xFFFFFFFF }; char object[0x60], copy[0x60];
    for (int i = 0; i < 9; ++i) for (int j = 0; j < 9; ++j) {
        memset(object, 0x5A, sizeof object); At<unsigned int>(object, 0x20) = value[i]; At<unsigned int>(object, 0x24) = value[j]; memcpy(copy, object, sizeof copy);
        CHECK((Function(object) & 0xFF) == (value[j] < value[i] ? 1u : 0u)); CHECK(!memcmp(object, copy, sizeof copy));
    }
    printf(g_fails ? "00c5e2a0_TEST FAIL\n" : "00c5e2a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
