// Behaviour test for 0x00C5E3F0: CSalFile::Attach(HANDLE)
// It links the row's own object. Expected from the code of Fable.exe: the handle at +4 is closed unless it is -1, before the new one is stored there; a 0 is closed as well.
#include <stdio.h>
#include <string.h>
typedef void* HANDLE; typedef unsigned long DWORD;
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned int, DWORD, DWORD*);
#pragma comment(lib, "kernel32.lib")
// the slot of this program's own import table that the function calls through
static void** Slot(const void* function, int size) { const unsigned char* code = (const unsigned char*)function; if (*code == 0xE9) code += 5 + *(const int*)(code + 1); for (int i = 0; i < size - 5; ++i) if (code[i] == 0xFF && code[i + 1] == 0x15) return *(void** const*)(code + i + 2); return 0; }
extern "C" void __fastcall Function(void* object, int, HANDLE device);
#pragma comment(linker, "/alternatename:@Function@12=?Attach@CSalFile@@QAEXPAX@Z")
extern "C" void __cdecl Unused() { CHECK(!"another function of the file"); }
#pragma comment(linker, "/alternatename:?SetConnectionState@CSalKsPin@@QAE_NW4KSSTATE@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?NotifyProc@CSalOutputKS@@CGKPAX@Z=_Unused")
#pragma comment(linker, "/alternatename:?Close@CSalEvent@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:_CodaFree=_Unused")
#pragma comment(linker, "/alternatename:_CodaMalloc=_Unused")
static DWORD g_object[3]; static int g_calls; static DWORD g_closed;
static int __stdcall Shut(HANDLE handle) { ++g_calls; g_closed = (DWORD)handle; CHECK(g_object[1] == (DWORD)handle); return 1; }
int main()
{
    void** slot = Slot((const void*)Function, 47); DWORD old; CHECK(slot != 0);
    if (slot) { CHECK(VirtualProtect(slot, 4, 4, &old)); void* real = *slot; *slot = (void*)Shut; static const DWORD values[] = { 0xFFFFFFFF, 0, 5, 0x80000000 };
        for (int a = 0; a < 4; ++a) for (int b = 0; b < 4; ++b) {
            g_object[0] = 0x11; g_object[1] = values[a]; g_object[2] = 0x33; g_calls = 0; g_closed = 0x99; Function(g_object, 0, (HANDLE)values[b]);
            CHECK(g_calls == (a != 0) && (!a || g_closed == values[a])); CHECK(g_object[0] == 0x11 && g_object[1] == values[b] && g_object[2] == 0x33);
        }
        *slot = real; }
    printf(g_fails ? "00c5e3f0_TEST FAIL\n" : "00c5e3f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
