// Behaviour test for 0x00C70A30: CSalRenderHrtfMMX::the deleting destructor -- the destructor, then the library's delete when bit 0 of the flags is set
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
#pragma comment(linker, "/alternatename:?ClearFilterHistory@CSalRenderHrtfMMX@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Process@CSalRenderHrtfMMX@@UAEXPBFAAY03PAH@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetGain@CSalRenderHrtfMMX@@UAEXMPBM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPosition@CSalRenderHrtfMMX@@UAEXMMMMPBM_N1@Z=_Unused")
extern "C" void* __fastcall Function(void* self, void* edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCSalRenderHrtfMMX@@UAEPAXI@Z")
static long g_self[4];
extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_self); Log("destroy"); }
extern "C" void __cdecl Free(void* self) { CHECK(self == g_self); Log("free"); }
#pragma comment(linker, "/alternatename:??1CSalRenderHrtfMMX@@UAE@XZ=@Destroy@4")
#pragma comment(linker, "/alternatename:_CodaFree=_Free")
int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) { CHECK(Function(g_self, 0, flags) == g_self); EXPECT(flags & 1 ? "destroy free " : "destroy "); }
    printf(g_fails ? "00c70a30_TEST FAIL\n" : "00c70a30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
