// Behaviour test for 0x00C5E180: CSalThread::Create(start, parameter, attributes, flags, stack size)
// It links the row's own object. Expected from the code of Fable.exe: one CreateThread(attributes, stack size, start, parameter, flags, address of +8); the handle goes to +4; true if it is not 0.
#include <stdio.h>
#include <string.h>
typedef void* HANDLE; typedef unsigned long DWORD;
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned int, DWORD, DWORD*);
#pragma comment(lib, "kernel32.lib")
// the slot of this program's own import table that the function calls through
static void** Slot(const void* function, int size) { const unsigned char* code = (const unsigned char*)function; if (*code == 0xE9) code += 5 + *(const int*)(code + 1); for (int i = 0; i < size - 5; ++i) if (code[i] == 0xFF && code[i + 1] == 0x15) return *(void** const*)(code + i + 2); return 0; }
extern "C" unsigned int __fastcall Function(void* object, int, void* start, void* parameter, void* attributes, unsigned int flags, unsigned int stack);
#pragma comment(linker, "/alternatename:@Function@28=?Create@CSalThread@@QAE_NP6GKPAX@Z0PAU_SECURITY_ATTRIBUTES@@II@Z")
extern "C" void __cdecl Unused() { CHECK(!"another function of the file"); }
#pragma comment(linker, "/alternatename:?SetConnectionState@CSalKsPin@@QAE_NW4KSSTATE@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?NotifyProc@CSalOutputKS@@CGKPAX@Z=_Unused")
#pragma comment(linker, "/alternatename:?Close@CSalEvent@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:_CodaFree=_Unused")
#pragma comment(linker, "/alternatename:_CodaMalloc=_Unused")
static DWORD g_object[4]; static int g_calls; static HANDLE g_answer;
static HANDLE __stdcall Make(void* attributes, DWORD stack, void* start, void* parameter, DWORD flags, DWORD* id)
{
    ++g_calls; CHECK(attributes == (void*)0x103 && stack == 0x105 && start == (void*)0x101 && parameter == (void*)0x102 && flags == 0x104 && id == &g_object[2]);
    *id = 0x77; return g_answer;
}
int main()
{
    void** slot = Slot((const void*)Function, 54); DWORD old; CHECK(slot != 0);
    if (slot) { CHECK(VirtualProtect(slot, 4, 4, &old)); void* real = *slot; *slot = (void*)Make; static const DWORD answers[] = { 0, 1, 0x100, 0xFFFFFFFF };
        for (int a = 0; a < 4; ++a) {
            g_object[0] = 0x11; g_object[1] = 0x22; g_object[2] = 0x33; g_object[3] = 0x44; g_calls = 0; g_answer = (HANDLE)answers[a];
            CHECK((Function(g_object, 0, (void*)0x101, (void*)0x102, (void*)0x103, 0x104, 0x105) & 0xFF) == (answers[a] != 0 ? 1u : 0u));
            CHECK(g_calls == 1 && g_object[0] == 0x11 && g_object[1] == answers[a] && g_object[2] == 0x77 && g_object[3] == 0x44);
        }
        *slot = real; }
    printf(g_fails ? "00c5e180_TEST FAIL\n" : "00c5e180_TEST PASS\n");
    return g_fails ? 1 : 0;
}
