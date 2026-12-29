// Behaviour test for 0x00C70BB0: CSalRenderHrtfSSE2::the destructor -- stores the class table and runs the base destructor
// The object is otherwise left alone.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCSalRenderHrtfSSE2@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?ClearFilterHistory@CSalRenderHrtfSSE2@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Process@CSalRenderHrtfSSE2@@UAEXPBFAAY03PAH@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetGain@CSalRenderHrtfSSE2@@UAEXMPBM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPosition@CSalRenderHrtfSSE2@@UAEXMMMMPBM_N1@Z=_Unused")
#pragma comment(linker, "/alternatename:_CodaFree=_Unused")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??1CSalRenderHrtfSSE2@@UAE@XZ")
static long g_self[0xC6C / 4];
extern "C" void __fastcall EndBase(void* self) { CHECK(self == g_self && g_self[0] != 0x5A5A5A5A); Log("base"); }
#pragma comment(linker, "/alternatename:??1CSalRender@@UAE@XZ=@EndBase@4")
int main()
{
    memset(g_self, 0x5A, sizeof g_self); Function(g_self); EXPECT("base "); for (int i = 1; i < 0xC6C / 4; ++i) CHECK(g_self[i] == 0x5A5A5A5A);
    printf(g_fails ? "00c70bb0_TEST FAIL\n" : "00c70bb0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
