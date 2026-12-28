// Behaviour test for 0x00C5E630: CSalOutputKS::Release()
// It links the row's own object. Expected from the code of Fable.exe: slot 5 (ReleaseBuffer) runs first, while the device is still open; then the handle at +8 is closed and set to -1;
// a handle of -1 is left alone. The handles are real ones.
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
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?Release@CSalOutputKS@@UAEXXZ")
static char g_object[0x60]; static HANDLE g_handle; static int g_calls;
static void __fastcall NoSlot(void*) { CHECK(false); }
static void __fastcall ReleaseBuffer(void* p) { ++g_calls; CHECK(p == g_object && At<HANDLE>(p, 8) == g_handle); if (g_handle != (HANDLE)-1 && (int)g_handle > 0) CHECK(IsOpen(g_handle)); }
int main()
{
    void* table[10]; for (int i = 0; i < 10; ++i) table[i] = (void*)NoSlot; table[5] = (void*)ReleaseBuffer;
    // 0: no device, 1: a real handle, 2 and 3: the values 0 and -2, handles for this class (only -1 means none)
    for (int open = 0; open < 4; ++open) {
        char want[sizeof g_object]; memset(g_object, 0x5A, sizeof g_object); At<void*>(g_object, 0) = table; g_handle = open == 3 ? (HANDLE)-2 : open == 2 ? 0 : open ? CreateEventA(0, 1, 0, 0) : (HANDLE)-1;
        At<HANDLE>(g_object, 8) = g_handle; memcpy(want, g_object, sizeof want); At<HANDLE>(want, 8) = (HANDLE)-1;
        g_calls = 0; Function(g_object); CHECK(g_calls == 1 && !memcmp(g_object, want, sizeof want)); if (open == 1) CHECK(!IsOpen(g_handle));
    }
    printf(g_fails ? "00c5e630_TEST FAIL\n" : "00c5e630_TEST PASS\n");
    return g_fails ? 1 : 0;
}
