// Behaviour test for 0x00C70120: CSalRenderHrtfMMX::the constructor -- empties both parameter sets and points at the 16-byte aligned parts of the buffers
// Every byte of the object, at all four places an object can have against a 16-byte boundary.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CSalRenderHrtfMMX@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCSalRenderHrtfMMX@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?ClearFilterHistory@CSalRenderHrtfMMX@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Process@CSalRenderHrtfMMX@@UAEXPBFAAY03PAH@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetGain@CSalRenderHrtfMMX@@UAEXMPBM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPosition@CSalRenderHrtfMMX@@UAEXMMMMPBM_N1@Z=_Unused")
#pragma comment(linker, "/alternatename:_CodaFree=_Unused")
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??0CSalRenderHrtfMMX@@QAE@XZ")
static char* g_self; static char g_memory[0x66C + 32];
extern "C" void* __fastcall MakeBase(void* self) { CHECK(self == g_self && At<long>(self, 0x1B8) == 0x5A5A5A5A); memset(self, 0x33, 0x28); Log("base"); return self; }
#pragma comment(linker, "/alternatename:??0CSalRender@@QAE@XZ=@MakeBase@4")
int main()
{
    for (int k = 0; k < 4; ++k) {
        memset(g_memory, 0x5A, sizeof g_memory); g_self = (char*)(((unsigned long)g_memory + 15) & ~15) + 4 * k; CHECK(Function(g_self) == g_self); EXPECT("base ");
        CHECK(At<void*>(g_self, 0) != (void*)0x33333333 && At<long>(g_self, 0x20) == 0x33333333); char* audio = At<char*>(g_self, 0x1B8); CHECK(!((long)audio & 15) && audio >= g_self + 0xA8 && audio < g_self + 0xB8); int i; for (i = 0x28; i < 0x1B8; ++i) CHECK(g_self[i] == 0x5A);
        static const long filters[4] = { 0x1BC, 0x1BC + 0x124, 0x404, 0x404 + 0x124 }; for (i = 0; i < 4; ++i) { char* f = g_self + filters[i]; char* c = At<char*>(f, 0x110); CHECK(!((long)c & 15) && c >= f && c < f + 16); At<long>(f, 0x110) = 0; }
        for (i = 0x1BC; i < 0x64C; ++i) if (g_self[i]) { CHECK(!"zero"); break; }
        CHECK(At<char*>(g_self, 0x64C) == g_self + 0x1BC && At<char*>(g_self, 0x650) == g_self + 0x404 && At<long>(g_self, 0x654) == 0 && At<long>(g_self, 0x654 + 4) == 0 && At<long>(g_self, 0x664) == 0 && At<long>(g_self, 0x668) == 0);
        CHECK(At<long>(g_self, 0x65C) == 0x5A5A5A5A && At<long>(g_self, 0x660) == 0x5A5A5A5A && g_self[0x66C] == 0x5A);            // the two shares are set by SetPosition only
    }
    printf(g_fails ? "00c70120_TEST FAIL\n" : "00c70120_TEST PASS\n");
    return g_fails ? 1 : 0;
}
