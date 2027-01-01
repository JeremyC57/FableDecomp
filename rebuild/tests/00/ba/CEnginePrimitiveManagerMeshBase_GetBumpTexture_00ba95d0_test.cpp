// Behaviour test for 0x00BA95D0, on the object of its unit 0x00BA5260 -- GetBumpTexture: index 0 gives the blank bump texture, composed textures go first, then the frame of the bank; a frame without a texture gives its blank one and no failure.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[8192], g_want[8192]; static void Add(char* to, const char* format, ...) { va_list v; va_start(v, format); vsprintf(to + strlen(to), format, v); va_end(v); strcat(to, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned long g_seed = 1; static int Roll(int n) { g_seed = g_seed * 214013 + 2531011; return (int)((g_seed >> 16) & 0x7fff) % n; }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                // what only other functions of the unit use
#pragma comment(linker, "/alternatename:??0CShadowRendererSceneData@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ApplyPixelShader@CShaderRenderManager@@QAEXABVCPixelShader@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?D3DAlphaBlendModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DAlphaFuncModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DPolyCullModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureFilterModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureMipMapModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureTransformModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureUVModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Unused")
#pragma comment(linker, "/alternatename:?DisablePixelShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DisableVertexShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EnablePixelShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EnableVertexShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EndOcclusionTest@CEngineOcclusionManager@@QAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPLightingManager@NEngineInternal@@3PAVCEngineLightingManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPOcclusionManager@NEngineInternal@@3PAVCEngineOcclusionManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPPrimitiveRendererSharedData@NEngineInternal@@3PAVCEnginePrimitiveRendererSharedData@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPPrimitiveTypeInfo@NEngineInternal@@3PAVCEnginePrimitiveTypeInfo@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPScreenEffectOutlineGlow@NEngineInternal@@3PAVCEngineScreenEffectOutlineGlow@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPShadowRenderer@NEngineInternal@@3PAVCEngineShadowRenderer@@A=_Unused")
#pragma comment(linker, "/alternatename:?GTopBitInByteTable@@3PAEA=_Unused")
#pragma comment(linker, "/alternatename:?GetMesh@C3DMeshInfo@@QBE_NAAV?$CCountedPointer@$$CBVC3DMesh2@@@@KK@Z=_Unused")
#pragma comment(linker, "/alternatename:?InitialiseHiddenMaterials@CEngineInternalPrimitiveMorphInfo@@QAEXABVC3DMesh2@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?PrepareOcclusionTest@CEnginePrimitiveManagerOcclusionBase@@IAEXAAVCEngineInternalPrimitiveOcclusionBase@@W4ERenderPassType@@AAK@Z=_Unused")
#pragma comment(linker, "/alternatename:?RealiseRenderState@CRenderStateManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ResetWorldTransform@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVC3DVector@@M@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVC4DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKMMMM@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetVSConstants@CShaderRenderManager@@AAEXJPBXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetWorldTransform@CRenderManagerCore@@QAEXABVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetWorldTransform@CShaderRenderManager@@QAEXABVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupDepthBufferTransform@CEngineScreenEffectOutlineGlow@@QAEXABVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupOutlineFillStates@CEnginePrimitiveRenderUtil@@QAEXABVCEngineMeshEffectOutline@@M@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupOutlineSmoothAlphaStencilMaskStates@CEnginePrimitiveRenderUtil@@QAEXABVCEngineMeshEffectOutline@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupOutlineSmoothFillStates@CEnginePrimitiveRenderUtil@@QAEXABVCEngineMeshEffectOutline@@M_NJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupOutlineSmoothStencilStates@CEnginePrimitiveRenderUtil@@QAEXABVCEngineMeshEffectOutline@@M@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupOutlineStencilStates@CEnginePrimitiveRenderUtil@@QAEXABVCEngineMeshEffectOutline@@M@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupShaderPointLights@CEngineLightingManager@@QAEXABVCEngineLocalLightArray@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupShaderSpotLight@CEngineLightingManager@@QAEXABVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupShadowFuncRenderStates@CEngineShadowRenderer@@QAEXJABVCMatrix3x4@@ABUCColorBufferDepthPackParameters@1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupStencilMask@CEnginePrimitiveRenderUtil@@QAEXPBVCEngineMeshEffect@@KW4ERenderPassType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_Unused")
#pragma comment(linker, "/alternatename:?StartOcclusionTest@CEngineOcclusionManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?UpdateAmbient@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateBoneTransform@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateCameraPos@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateCombinedProjectionTransform@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateFogColour@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateGlobalLightingStates@CEngineLightingManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateLightGlobals@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateLocalisedSphereMapping@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceFogTransform@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceLighting@CShaderRenderManager@@AAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceTextureTransform@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdatePixelShader@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdatePixelShaderConstants@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceFogTransform@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceLighting@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceTextureTransform@CShaderRenderManager@@AAEXXZ=_Unused")
// a graphic bank with 10 graphics: 1..6 are loaded, 7..9 are not (the record of 9 stands there without a texture); 50 is not in the bank
struct STexture { int Id; }; static STexture g_own[10], g_composed[60][2], g_bankBlank[8], g_frameBlank[10], g_old[2]; enum { MISSING = 50 };
static char g_bank[0x200], g_list[10][0x2c], g_info[10][0x10], g_data[10][0x44], g_graphic[0x24], g_frameOf[10][0xc]; static const int kFrame = 77;
extern "C" { void* g_renderer; } static char g_rendererObject[8]; static bool g_forceWorks;
static int InfoIndex(const void* p) { int i = ((const char*)p - g_info[0]) / 0x10; CHECK(i >= 0 && i < 10 && p == g_info[i]); return i; }
extern "C" const void* __fastcall BankBlank(void* bank, void*, int type) { CHECK(bank == g_bank); Add(g_log, "blank%d", type); return &g_bankBlank[type & 7]; }
extern "C" const void* __fastcall FrameBlank(void* frame) { int i = InfoIndex(frame); Add(g_log, "frameblank%d", i); return &g_frameBlank[i]; }
static void* g_made[10]; static int IndexOfData(const void* p) { for (int i = 0; i < 10; ++i) if (p == g_made[i] || p == g_data[i]) return i; CHECK(!"frame data"); return 0; }
extern "C" void* __fastcall MakeFrame(void* self, void*, void* frame) { int i = InfoIndex(frame); Add(g_log, "make%d", i); memset(self, 0, 0x44); g_made[i] = self; return self; }
extern "C" void __fastcall BeginLoading(void* data, void*, unsigned long mipmap, unsigned long flags) { Add(g_log, "begin%d,%lu,%lu", IndexOfData(data), mipmap, flags); }
extern "C" bool __fastcall ForceFrame(void* frame, void*, unsigned long flags) { int i = InfoIndex(frame); Add(g_log, "force%d,%lu", i, flags); if (!g_forceWorks) return false; At<void*>(At<void*>(frame, 8), 0x1c) = g_frameOf[i]; At<void*>(g_frameOf[i], 8) = &g_own[i]; return true; }
#pragma comment(linker, "/alternatename:?GPPrimitiveRenderer@NEngineInternal@@3PAVCEnginePrimitiveRenderer@@A=_g_renderer")
#pragma comment(linker, "/alternatename:?GetBlankTexture@CGraphicDataBank@@QBEPBVCTexture@@W4ETextureType@1@@Z=@BankBlank@12")
#pragma comment(linker, "/alternatename:?GetBlankTexture@CGraphicInfoFrame@@QBEPBVCTexture@@XZ=@FrameBlank@4")
#pragma comment(linker, "/alternatename:??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z=@MakeFrame@12")
#pragma comment(linker, "/alternatename:?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z=@BeginLoading@16")
#pragma comment(linker, "/alternatename:?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z=@ForceFrame@12")
static void Bank()
{
    memset(g_bank, 0x5A, sizeof g_bank); At<int>(g_bank, 0x194) = kFrame; At<void*>(g_bank, 0x1e0) = g_list[0]; At<void*>(g_bank, 0x1e4) = g_list[0] + sizeof g_list; At<void*>(g_graphic, 0x20) = g_bank; g_renderer = g_rendererObject;
    for (int i = 0; i < 10; ++i) {
        At<void*>(g_list[i], 0x28) = g_info[i]; memset(g_info[i], 0, 0x10); At<void*>(g_info[i], 0xc) = g_graphic; g_made[i] = 0; memset(g_data[i], 0, 0x44); At<int>(g_data[i], 0x3c) = kFrame;
        if (i != 7 && i != 8) At<void*>(g_info[i], 8) = g_data[i]; if (i < 7) { At<void*>(g_data[i], 0x1c) = g_frameOf[i]; At<void*>(g_frameOf[i], 8) = &g_own[i]; } }
}
// the reference: what one request to a frame gives (0 = no texture) and which loads it starts
static int g_level[10]; static bool g_file[10];
static const void* WantFrame(int i, unsigned long mipmap, unsigned long flags)
{
    bool record = i != 7 && i != 8, loaded = i < 7;
    if (loaded && mipmap >= (unsigned long)g_level[i]) return &g_own[i];                                   // good enough as it is
    if (!record) Add(g_want, "make%d", i);
    Add(g_want, "begin%d,%lu,%lu", i, mipmap, flags);
    if (loaded) { if (!(flags & 16) || !g_file[i]) return &g_own[i]; Add(g_want, "begin%d,%lu,%lu", i, mipmap, flags); }   // a better one is loading; only flag 16 with its file waits for it
    if (!(flags & 1)) return 0;
    Add(g_want, "force%d,%lu", i, flags); return g_forceWorks ? &g_own[i] : 0;
}
static void Scene()
{
    Bank(); g_log[0] = g_want[0] = 0; g_forceWorks = Roll(2) != 0; g_rendererObject[4] = (char)(Roll(3) == 0);
    for (int i = 0; i < 10; ++i) { g_level[i] = Roll(4); g_file[i] = Roll(2) != 0; if (i < 7) { At<signed char>(g_data[i], 0x38) = (signed char)g_level[i]; At<void*>(g_data[i], 0x30) = g_file[i] ? g_data[i] : 0; } }
}
static void Compare(int k, const void* got, const void* want) { if (got != want || strcmp(g_log, g_want)) { ++g_fails; printf("case %d: %p, ran      %s\n   %p, expected %s\n", k, got, g_log, want, g_want); } for (int i = 0; i < 10; ++i) if (g_made[i]) ::operator delete(g_made[i]); }
static char g_surfaces[16];
extern "C" const void* __fastcall Composed(long& index, void* surfaces, unsigned long mipmap, bool bump, void* bank) { CHECK(surfaces == g_surfaces && bank == g_bank); Add(g_log, "composed%ld,%lu,%d", index, mipmap, bump); return index % 3 == 0 ? &g_composed[index][bump] : 0; }
#pragma comment(linker, "/alternatename:?GetComposedTexture@CEnginePrimitiveManagerMeshBase@@CIPBVCTexture@@AAJAAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@K_NPBVCGraphicDataBank@@@Z=@Composed@20")
extern "C" const void* __fastcall Function(void* material, void* surfaces, unsigned long mipmap, bool* failed, void* bank, bool force);
#pragma comment(linker, "/alternatename:@Function@24=?GetBumpTexture@CEnginePrimitiveManagerMeshBase@@SIPBVCTexture@@PBVC3DMeshMaterial@@PAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@KAA_NPBVCGraphicDataBank@@_N@Z")
int main()
{
    static char material[0x30]; int none = 0, composed = 0, waited = 0;
    for (int k = 0; k < 40000 && g_fails < 5; ++k) {
        Scene(); int index = Roll(10); if (index == 10) index = 0; unsigned long mipmap = Roll(5); bool force = Roll(2) != 0, surfaces = Roll(2) != 0, failed = false, wantFailed = false; const void* want = 0;
        memset(material, 0x5A, sizeof material); At<int>(material, 0x14) = index; unsigned long flags = force || g_rendererObject[4] ? 17 : 0;
        if (index == 0) { Add(g_want, "blank4"); want = &g_bankBlank[4]; }
        else {
            if (surfaces) { Add(g_want, "composed%d,%lu,1", index, mipmap); if (index % 3 == 0) { want = &g_composed[index][1]; ++composed; } }
            if (!want && (want = WantFrame(index, mipmap, flags)) == 0) { Add(g_want, "frameblank%d", index); want = &g_frameBlank[index]; ++none; }
        }
        const void* got = Function(material, surfaces ? g_surfaces : 0, mipmap, &failed, g_bank, force); CHECK(failed == wantFailed); waited += strstr(g_want, "force") != 0; Compare(k, got, want);
    }
    CHECK(none > 1000 && composed > 1000 && waited > 1000);
    printf(g_fails ? "00ba95d0_TEST FAIL\n" : "00ba95d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
