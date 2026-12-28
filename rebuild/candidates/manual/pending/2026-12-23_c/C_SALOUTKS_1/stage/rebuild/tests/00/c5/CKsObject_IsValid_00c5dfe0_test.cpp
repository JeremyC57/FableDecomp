// Behaviour test for 0x00C5DFE0: CSalFile::IsOpen() const
// It links the row's own object. Expected from the code of Fable.exe: true for every handle at +4 but -1; 0 counts as open.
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
extern "C" unsigned int __fastcall Function(const void* object);
#pragma comment(linker, "/alternatename:@Function@4=?IsOpen@CSalFile@@QBE_NXZ")
int main()
{
    static const int value[] = { 0, 1, 0x7FFFFFFF, (int)0x80000000, -2, -1 };
    for (int i = 0; i < 6; ++i) { int object[3] = { 0x5A5A5A5A, value[i], 0x5A5A5A5A }; CHECK((Function(object) & 0xFF) == (value[i] != -1 ? 1u : 0u)); CHECK(object[0] == 0x5A5A5A5A && object[1] == value[i] && object[2] == 0x5A5A5A5A); }
    printf(g_fails ? "00c5dfe0_TEST FAIL\n" : "00c5dfe0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
