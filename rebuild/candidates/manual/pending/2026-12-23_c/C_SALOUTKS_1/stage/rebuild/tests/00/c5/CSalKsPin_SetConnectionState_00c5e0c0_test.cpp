// Behaviour test for 0x00C5E0C0: CSalKsPin::SetConnectionState(KSSTATE state)
// It links the row's own object. Expected from the code of Fable.exe: one call of SetProperty for the pin with the connection property set, property 0, the state and size 4; its answer comes back.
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
static char g_pin[8]; static long g_state; static int g_calls, g_answer;
extern "C" int __fastcall SetProperty(void* pin, void*, const GUID& set, unsigned long id, const long* state, unsigned long size)
{
    static const GUID connection = { 0x1d58c920, 0xac9b, 0x11cf, { 0xa5, 0xd6, 0x28, 0xdb, 0x04, 0xc1, 0x00, 0x00 } };
    ++g_calls; CHECK(pin == g_pin && !memcmp(&set, &connection, sizeof connection) && id == 0 && *state == g_state && size == 4); return g_answer;
}
#pragma comment(linker, "/alternatename:?SetProperty@CSalKsPin@@QAE_NABU_GUID@@KPAXK@Z=@SetProperty@24")
extern "C" unsigned int __fastcall Function(void* object, void*, long state);
#pragma comment(linker, "/alternatename:@Function@12=?SetConnectionState@CSalKsPin@@QAE_NW4KSSTATE@@@Z")
int main()
{
    for (g_state = 0; g_state < 4; ++g_state) for (g_answer = 0; g_answer < 2; ++g_answer) { g_calls = 0; CHECK((Function(g_pin, 0, g_state) & 0xFF) == (unsigned)g_answer && g_calls == 1); }
    printf(g_fails ? "00c5e0c0_TEST FAIL\n" : "00c5e0c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
