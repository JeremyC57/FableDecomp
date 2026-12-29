// Behaviour test for 0x00B4B720 CEnginePrimitiveRenderer2D: the scalar deleting destructor, linked with the object of the row.
// the destructor runs, the block is freed only when bit 0 of the flags is set, the object comes back.
// The row's function and its callees are bound by their decorated names; the callees stand here and write down their calls.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>

static int g_bad = 0; static char g_log[8192]; static int g_logLength = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void ClearLog() { g_logLength = 0; g_log[0] = 0; }
static void Log(const char* format, ...)
{
    va_list list; va_start(list, format);
    if (g_logLength < 7900) g_logLength += vsprintf(g_log + g_logLength, format, list);
    va_end(list);
}
static void CheckLog(const char* expected, int line)
{
    if (std::strcmp(g_log, expected) != 0) { ++g_bad; std::printf("line %d: calls\n  are  %s\n  want %s\n", line, g_log, expected); }
    ClearLog();
}
#define CHECKLOG(s) CheckLog(s, __LINE__)
template <class T> static T& At(void* block, int offset) { return *(T*)((char*)block + offset); }

#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GCEnginePrimitiveRenderer2D@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CEnginePrimitiveRenderer2D@@UAE@XZ=@Destructor@4")
extern "C" void __cdecl Unused() { std::printf("a call that does not belong here\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?AddStaticShadowData@CEnginePrimitiveManager@@UAEXAAVCEngineInternalPrimitiveBase@@AAVCShadowSceneContext@NEngineShadowRenderer@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderNonsortedPrimitives@CEnginePrimitiveManager@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Render2DPrimitive@CEnginePrimitiveManager2DParticleGroup@@UAEXAAVCEngineInternalPrimitiveBase@@AAVCEngineSubPrimitiveChain@@W4ESubPrimitiveType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PreloadPrimitive@CEnginePrimitiveManager@@UAE_NAAVCEngineInternalPrimitiveBase@@ABVC3DVector@@K@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderPrimitiveToShadowBuffer@CEnginePrimitiveManager@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderPrimitive@CEnginePrimitiveManager2DParticleGroup@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderBoundingVolume@CEnginePrimitiveManager@@UAEXAAVCEngineSubPrimitiveBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RenderSubPrimitive@CEnginePrimitiveManager2DParticleGroup@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameEnd@CEnginePrimitiveManager@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameStart@CEnginePrimitiveManager@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetSupportedTypes@CEnginePrimitiveManager2DParticleGroup@@UBEXAAVCEnginePrimitiveTypeList@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CreateInternalPrimitive@CEnginePrimitiveManager2DParticleGroup@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CEnginePrimitiveManagerParticleGroup@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?RegisterPrimitiveManager@CEnginePrimitiveTypeInfo@@QAEXPAVCEnginePrimitiveManager@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GPPrimitiveTypeInfo@NEngineInternal@@3PAVCEnginePrimitiveTypeInfo@@A=_Unused")
#pragma comment(linker, "/alternatename:?OnRestoreDefaultPoolResources@CEngineComponent@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnReleaseDefaultPoolResources@CEngineComponent@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?PeekSceneFilterFlags@CEnginePrimitiveRenderer2D@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetConsoleEnableFunctionName@CEnginePrimitiveRenderer2D@@UAE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?PausedWorldFrameUpdate@CEngineComponent@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?WorldFrameUpdate@CEngineComponent@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?PostLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PreLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Render@CEnginePrimitiveRenderer2D@@UAEXABVCEngineComponentRenderParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?LoadNewScene@CEngineComponent@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameEnd@CEnginePrimitiveRenderer2D@@UAEXABVCEngineComponentParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameStart@CEnginePrimitiveRenderer2D@@UAEXABVCEngineComponentParams@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GPEngineDef@NEngineInternal@@3PBVCEngineDef@@B=_Unused")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCEnginePrimitive2DViewportManager@@@@QAEXPAVCEnginePrimitive2DViewportManager@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CEnginePrimitive2DViewportManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCEnginePrimitiveManager2DParticleGroup@@@@QAEXPAVCEnginePrimitiveManager2DParticleGroup@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCEnginePrimitiveManager2DSprites@@@@QAEXPAVCEnginePrimitiveManager2DSprites@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CEnginePrimitiveManager2DSprites@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCEnginePrimitiveManager2DAnimatedMeshes@@@@QAEXPAVCEnginePrimitiveManager2DAnimatedMeshes@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CEnginePrimitiveManager2DAnimatedMeshes@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCEnginePrimitiveManager2DStaticMeshes@@@@QAEXPAVCEnginePrimitiveManager2DStaticMeshes@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CEnginePrimitiveManager2DStaticMeshes@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CEngineComponent@@QAE@XZ=_Unused")
static bool g_logs = false;
extern "C" void* __fastcall DeletingDestructor(void* self, void*, unsigned int flags);
extern "C" void __fastcall Destructor(void* self) { Log("destructor%d ", self); }
void __cdecl operator delete(void* block) { if (g_logs) Log("free%d ", block); else std::free(block); }
int main()
{
    g_logs = true;
    CHECK(DeletingDestructor((void*)64, 0, 0) == (void*)64); CHECKLOG("destructor64 ");
    CHECK(DeletingDestructor((void*)64, 0, 1) == (void*)64); CHECKLOG("destructor64 free64 ");
    CHECK(DeletingDestructor((void*)64, 0, 2) == (void*)64); CHECKLOG("destructor64 "); CHECK(DeletingDestructor((void*)64, 0, 4) == (void*)64); CHECKLOG("destructor64 ");
    CHECK(DeletingDestructor((void*)64, 0, 0x7FFFFFFF) == (void*)64); CHECKLOG("destructor64 free64 ");
    g_logs = false;
    if (g_bad) { std::printf("00b4b720 FAIL\n"); return 1; }
    std::printf("PASS_00b4b720\n");
    return 0;
}
