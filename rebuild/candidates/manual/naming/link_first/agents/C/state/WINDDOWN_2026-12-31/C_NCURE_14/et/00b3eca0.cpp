// Links the row's object: the scalar deleting destructor of CEngineResourceManager. The destructor (bound here), then operator delete for the object when bit 0 of the flags is set; the object's address comes back.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[8]; static int g_logs = 0; static void* g_who[8]; static void Log(char c, void* p) { g_log[g_logs] = c; g_who[g_logs++] = p; g_log[g_logs] = 0; }
extern "C" void __fastcall Destroy(void* self, int) { Log('D', self); }
void __cdecl operator delete(void* p) { Log('F', p); }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GCEngineResourceManager@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CEngineResourceManager@@UAE@XZ=@Destroy@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?OnRestoreDefaultPoolResources@CEngineComponent@@UAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?OnReleaseDefaultPoolResources@CEngineComponent@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GetConsoleEnableFunctionName@CEngineComponent@@UAE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?PausedWorldFrameUpdate@CEngineComponent@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?WorldFrameUpdate@CEngineComponent@@UAEX_N@Z=_Never")
#pragma comment(linker, "/alternatename:?PostLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?PreLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Render@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?LoadNewScene@CEngineComponent@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?FrameEnd@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?FrameStart@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:??1CEngineComponent@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?ProcessLoading@CEngineResourceManager@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnRestoreDefaultPoolResources@CEngineResourceManager@@EAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?OnReleaseDefaultPoolResources@CEngineResourceManager@@EAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?PeekSceneFilterFlags@CEngineResourceManager@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?WorldFrameUpdate@CEngineResourceManager@@UAEX_N@Z=_Never")
#pragma comment(linker, "/alternatename:?Render@CEngineResourceManager@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?FrameEnd@CEngineResourceManager@@UAEXABVCEngineComponentParams@@@Z=_Never")
int main()
{
    int object[4], f; static const unsigned int flags[6] = { 0, 1, 2, 3, 0x100, 0xFFFFFFFF };
    for (f = 0; f < 6; ++f) { bool freed = (flags[f] & 1) != 0; g_logs = 0; CHECK(Row(&object[1], 0, flags[f]) == &object[1]); CHECK(std::strcmp(g_log, freed ? "DF" : "D") == 0 && g_who[0] == &object[1] && (!freed || g_who[1] == &object[1])); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_00b3eca0_TEST PASS\n");
    return 0;
}
