// Behaviour test for 0x00C5E1C0: CSalThread::Close()
// It links the row's own object. Expected from the code of Fable.exe: the thread handle at +4 is closed and set to 0; 0 is left alone. The handles are real ones.
// The object holds ReleaseBuffer 0x00C5EAD0 too, which this test does not run: its two outside callees stand here only for the linker.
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
static bool IsOpen(HANDLE h) { DWORD flags; return GetHandleInformation(h, &flags) != 0; }
static void Unused() { CHECK(false); } extern "C" void __cdecl CodaFree(void*) { Unused(); }
extern "C" int __fastcall SetProperty(void*, void*, const GUID&, unsigned long, const long*, unsigned long) { Unused(); return 0; }
#pragma comment(linker, "/alternatename:?SetProperty@CSalKsPin@@QAE_NABU_GUID@@KPAXK@Z=@SetProperty@24")
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?Close@CSalThread@@QAEXXZ")
int main()
{
    for (int open = 0; open < 2; ++open) {
        HANDLE h = open ? CreateEventA(0, 1, 0, 0) : 0, other = CreateEventA(0, 1, 0, 0); HANDLE object[3] = { other, h, other };
        Function(object); CHECK(object[0] == other && object[1] == 0 && object[2] == other && IsOpen(other)); if (open) CHECK(!IsOpen(h)); CloseHandle(other);
        Function(object); CHECK(object[1] == 0);
    }
    printf(g_fails ? "00c5e1c0_TEST FAIL\n" : "00c5e1c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
