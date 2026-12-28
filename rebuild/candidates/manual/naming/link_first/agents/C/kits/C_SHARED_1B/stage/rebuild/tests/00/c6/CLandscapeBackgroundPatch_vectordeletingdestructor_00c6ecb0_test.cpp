// Behaviour test for 0x00C6ECB0: the deleting destructor of CSalRenderDisable
// It links the row's own object. Expected from the code of Fable.exe: the destructor runs once; the memory is given back only when bit 0 of the flags is set; the object is returned.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* object, void* edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCSalRenderDisable@@UAEPAXI@Z")
extern "C" void __fastcall Destroy(void* p) { Say("render", p); }
#pragma comment(linker, "/alternatename:??1CSalRenderDisable@@UAE@XZ=@Destroy@4")
extern "C" void __cdecl CodaFree(void* p) { Say("delete", p); }
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?SetPosition@CSalRenderDisable@@UAEXMMMMPBM_N1@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetGain@CSalRenderDisable@@UAEXMPBM_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?Process@CSalRenderDisable@@UAEXPBFAAY03PAH@Z=_Unused")
#pragma comment(linker, "/alternatename:?ClearFilterHistory@CSalRender@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??0CSalRender@@QAE@XZ=_Unused")
int main()
{
    g_on = true;
    for (unsigned int flags = 0; flags < 6; ++flags) { CHECK(Function(g_object, 0, flags) == g_object); EXPECT((flags & 1) ? "render@0 delete@0 " : "render@0 "); }
    for (int i = 0; i < (int)sizeof g_object; ++i) CHECK(!g_object[i]);
    g_on = false;
    printf(g_fails ? "00c6ecb0_TEST FAIL\n" : "CLandscapeBackgroundPatch_00c6ecb0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
