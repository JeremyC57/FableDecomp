// Behaviour test for 0x00B4ABB0 CEnginePrimitiveRenderer2D::AddPrimitiveManager(), linked with the object of the row.
// the counted pointer is copied to the end of the list (the list grows when it is full), its count goes up by one, and the manager itself is registered.
// Empty pointers are put in and registered too.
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

#pragma comment(linker, "/alternatename:@AddManager@12=?AddPrimitiveManager@CEnginePrimitiveRenderer2D@@AAEXABV?$CCountedPointer@VCEnginePrimitiveManager@@@@@Z")
#pragma comment(linker, "/alternatename:?RegisterPrimitiveManager@CEnginePrimitiveTypeInfo@@QAEXPAVCEnginePrimitiveManager@@@Z=@RegisterManager@12")
#pragma comment(linker, "/alternatename:?GPPrimitiveTypeInfo@NEngineInternal@@3PAVCEnginePrimitiveTypeInfo@@A=_g_types")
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
#pragma comment(linker, "/alternatename:??1CEnginePrimitiveRenderer2D@@UAE@XZ=_Unused")
// A counted pointer is the object and its count { users, function that deletes, object }.
extern "C" void __fastcall AddManager(void* self, void*, void** manager);
extern "C" { void* g_types = (void*)66; }
static char g_self[0x380], g_managers[12]; static long g_counts[12][3]; static int g_calls;
extern "C" void __fastcall RegisterManager(void* self, void*, void* manager) { CHECK(self == g_types); Log("register%d ", manager ? (int)((char*)manager - g_managers) : -1); ++g_calls; }
int main()
{
    std::memset(g_self, 0xCC, sizeof g_self); std::memset(g_self + 0xC, 0, 12); int i, k; char expected[40];
    for (i = 0; i < 12; ++i) {
        void* pointer[2] = { i == 5 ? 0 : g_managers + i, i == 5 ? 0 : g_counts[i] }; g_counts[i][0] = 10 + i;
        void** before = At<void**>(g_self, 0xC); const bool full = At<void**>(g_self, 0x10) == At<void**>(g_self, 0x14);
        AddManager(g_self, 0, pointer); sprintf(expected, "register%d ", i == 5 ? -1 : i); CHECKLOG(expected); CHECK(g_calls == i + 1);
        void** list = At<void**>(g_self, 0xC); CHECK(full || list == before); CHECK(At<void**>(g_self, 0x10) == list + 2 * (i + 1));
        const int room = i < 1 ? 1 : i < 2 ? 2 : i < 4 ? 4 : i < 8 ? 8 : 16; CHECK(At<void**>(g_self, 0x14) == list + 2 * room);
        CHECK(pointer[0] == (i == 5 ? 0 : g_managers + i) && pointer[1] == (i == 5 ? 0 : g_counts[i]));
        for (k = 0; k <= i; ++k) CHECK(list[2 * k] == (k == 5 ? 0 : g_managers + k) && list[2 * k + 1] == (k == 5 ? 0 : g_counts[k]) && g_counts[k][0] == (k == 5 ? 15 : 11 + k));
    }
    for (i = 0; i < 0xC; ++i) CHECK((unsigned char)g_self[i] == 0xCC); for (i = 0x18; i < (int)sizeof g_self; ++i) CHECK((unsigned char)g_self[i] == 0xCC);
    if (g_bad) { std::printf("00b4abb0 FAIL\n"); return 1; }
    std::printf("00b4abb0_TEST PASS\n");
    return 0;
}
