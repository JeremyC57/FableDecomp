// Behaviour test for 0x00C5DFF0: CSalFile::operator void*()
// It links the row's own object. Expected from the code of Fable.exe: the word at +4 comes back, whatever it is, and nothing is changed.
#include <stdio.h>
#include <string.h>
typedef void* HANDLE; typedef unsigned long DWORD;
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=??BCSalFile@@QAEPAXXZ")
extern "C" void __cdecl Unused() { CHECK(!"another function of the file"); }
#pragma comment(linker, "/alternatename:?SetConnectionState@CSalKsPin@@QAE_NW4KSSTATE@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?NotifyProc@CSalOutputKS@@CGKPAX@Z=_Unused")
#pragma comment(linker, "/alternatename:?Close@CSalEvent@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:_CodaFree=_Unused")
#pragma comment(linker, "/alternatename:_CodaMalloc=_Unused")
#pragma comment(lib, "kernel32.lib")
int main()
{
    static const DWORD values[] = { 0, 1, 0xFFFFFFFF, 0x80000000, 0x12345678 };
    for (int i = 0; i < 5; ++i) { DWORD object[3] = { 0x11, values[i], 0x33 }; CHECK(Function(object) == (void*)values[i]); CHECK(object[0] == 0x11 && object[1] == values[i] && object[2] == 0x33); }
    printf(g_fails ? "00c5dff0_TEST FAIL\n" : "00c5dff0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
