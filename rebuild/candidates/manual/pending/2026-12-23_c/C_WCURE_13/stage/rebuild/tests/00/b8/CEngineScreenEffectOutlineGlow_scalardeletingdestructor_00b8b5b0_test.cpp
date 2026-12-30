// Links the row's object: the scalar deleting destructor of CEngineScreenEffectOutlineGlow. The destructor first (bound here), then operator delete when bit 0 of the flags is set; the object comes back.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_ended = 0, g_deleted = 0; static void *g_what = 0; static char g_log[4]; static int g_logs = 0;
extern "C" void __fastcall End(void* self, int) { ++g_ended; g_what = self; g_log[g_logs++] = 'E'; }
void __cdecl operator delete(void* p) { ++g_deleted; CHECK(p == g_what); g_log[g_logs++] = 'D'; }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GCEngineScreenEffectOutlineGlow@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CEngineScreenEffectOutlineGlow@@UAE@XZ=@End@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
extern "C" unsigned long g_nothing[256]; unsigned long g_nothing[256];
#pragma comment(linker, "/alternatename:??_GCSurface@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:??_GCRenderTarget@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetDebugName@CShaderBase@@MBE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:??_GCShaderBase@@MAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?CountReferences@CVertexShader@@EAEKXZ=_Never")
#pragma comment(linker, "/alternatename:??_GCVertexShader@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?CountReferences@CPixelShader@@EAEKXZ=_Never")
#pragma comment(linker, "/alternatename:??_GCPixelShader@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?OnRestoreDefaultPoolResources@CEngineComponent@@UAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?OnReleaseDefaultPoolResources@CEngineComponent@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?PeekSceneFilterFlags@CEngineScreenEffectOutlineGlow@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?GetConsoleEnableFunctionName@CEngineScreenEffectOutlineGlow@@UAE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?PausedWorldFrameUpdate@CEngineComponent@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?WorldFrameUpdate@CEngineComponent@@UAEX_N@Z=_Never")
#pragma comment(linker, "/alternatename:?PostLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?PreLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Render@CEngineScreenEffectOutlineGlow@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?LoadNewScene@CEngineComponent@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?FrameEnd@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?FrameStart@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPixelShader@CShaderResource@@QBE?AVCPixelShader@@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetVertexShader@CShaderResource@@QBE?AVCVertexShader@@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Never")
#pragma comment(linker, "/alternatename:?AllocateTexture@CGPUScratchBufferTextureManager@@QAEJJABVC2DExtentsI@@JABVCPixelFormat@@K_N@Z=_Never")
#pragma comment(linker, "/alternatename:?AllocteMemoryPage@CGPUScratchBufferTextureManager@@QAEJJ_N@Z=_Never")
#pragma comment(linker, "/alternatename:?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CPixelShader@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0CVertexShader@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0CEngineComponent@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_g_nothing")
int main()
{
    static const unsigned int flags[6] = { 0, 1, 2, 3, 0x100, 0x101 }; int i; char object[8];
    for (i = 0; i < 6; ++i) { g_ended = g_deleted = g_logs = 0; g_log[0] = g_log[1] = 0; CHECK(Row(object, 0, flags[i]) == object && g_ended == 1 && g_what == object && g_deleted == (int)(flags[i] & 1) && g_log[0] == 'E'); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("PASS_00b8b5b0\n");
    return 0;
}
