// Behaviour test for 0x00C71400: CSalRenderHrtfSSE2::the deleting destructor -- the destructor, then the library's delete when bit 0 of the flags is set
// Flags 0 to 3; the call returns the object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CSalRender@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearFilterHistory@CSalRenderHrtfSSE2@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Process@CSalRenderHrtfSSE2@@UAEXPBFAAY03PAH@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetGain@CSalRenderHrtfSSE2@@UAEXMPBM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPosition@CSalRenderHrtfSSE2@@UAEXMMMMPBM_N1@Z=_Unused")
extern "C" void* __fastcall Function(void* self, void* edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCSalRenderHrtfSSE2@@UAEPAXI@Z")
static long g_self[4];
extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_self); Log("destroy"); }
extern "C" void __cdecl Free(void* self) { CHECK(self == g_self); Log("free"); }
#pragma comment(linker, "/alternatename:??1CSalRenderHrtfSSE2@@UAE@XZ=@Destroy@4")
#pragma comment(linker, "/alternatename:_CodaFree=_Free")
int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) { CHECK(Function(g_self, 0, flags) == g_self); EXPECT(flags & 1 ? "destroy free " : "destroy "); }
    printf(g_fails ? "00c71400_TEST FAIL\n" : "00c71400_TEST PASS\n");
    return g_fails ? 1 : 0;
}
