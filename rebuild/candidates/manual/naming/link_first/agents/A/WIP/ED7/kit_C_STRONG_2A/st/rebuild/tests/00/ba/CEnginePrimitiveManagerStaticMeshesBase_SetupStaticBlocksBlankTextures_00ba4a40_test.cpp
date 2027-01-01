// Behaviour test for 0x00BA4A40, on the object of its unit 0x00BA5260 -- SetupStaticBlocksBlankTextures: done already when frame and stages are the recorded ones; else one pair of blank textures of the kind of the material's graphics goes to every block.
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
#pragma comment(linker, "/alternatename:?GetComposedTexture@CEnginePrimitiveManagerMeshBase@@CIPBVCTexture@@AAJAAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@K_NPBVCGraphicDataBank@@@Z=_Unused")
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
extern "C" bool __fastcall Function(void* self, void*, void* primitive, void* instance, void* stages, void* material, bool* already);
#pragma comment(linker, "/alternatename:@Function@28=?SetupStaticBlocksBlankTextures@CEnginePrimitiveManagerStaticMeshesBase@@AAE_NAAVC3DPrimitive2@@AAVCEngineInternalPrimitiveStaticMesh@@AAVC3DTextureStages@@PBVC3DMeshMaterial@@PA_N@Z")
int main()
{
    static char primitive[0x90], wantPrimitive[0x90], blocks[4][0x20], wantBlocks[4][0x20], material[0x30], instance[0x60], info[8], meshData[0x3d8], graphics[10][0x24], stages[12]; int same = 0, done = 0; static const char old = 0;
    for (int k = 0; k < 40000 && g_fails < 5; ++k) {
        Bank(); g_log[0] = g_want[0] = 0; memset(primitive, 0x5A, sizeof primitive); memset(blocks, 0x5A, sizeof blocks); memset(material, 0x5A, sizeof material); memset(instance, 0x5A, sizeof instance); memset(stages, 0, sizeof stages);
        for (int i = 0; i < 10; ++i) { memset(graphics[i], 0x5A, sizeof graphics[i]); At<int>(graphics[i], 0x1c) = Roll(8); At<void*>(g_info[i], 0xc) = graphics[i]; }
        int near_ = Roll(6), diffuse = Roll(3) - 1, bump = Roll(3) - 1, di = Roll(10), bi = Roll(10), count = Roll(5); bool blank = Roll(2) != 0, already = Roll(2) != 0;
        At<void*>(instance, 0x50) = info; At<void*>(info, 4) = meshData; At<void*>(meshData, 0x3d4) = g_bank; At<int>(material, 0x10) = di; At<int>(material, 0x14) = bi;
        At<int>(stages, 0) = diffuse; At<int>(stages, 4) = bump; At<bool>(stages, 8) = blank; At<int>(primitive, 0x40) = count; At<void*>(primitive, 0x44) = blocks[0];
        At<int>(primitive, 0x6c) = diffuse + (near_ == 1); At<int>(primitive, 0x70) = bump + (near_ == 2); At<bool>(primitive, 0x74) = (near_ == 3) != blank; At<int>(primitive, 0x7c) = kFrame - (near_ == 4);
        for (int b = 0; b < 4; ++b) At<const void*>(blocks[b], 0x14) = At<const void*>(blocks[b], 0x18) = &old;
        memcpy(wantPrimitive, primitive, sizeof primitive); memcpy(wantBlocks, blocks, sizeof blocks); bool equal = near_ == 0 || near_ == 5; equal ? ++same : ++done;
        if (!equal) {
            if (diffuse != -1) { int type = di ? At<int>(graphics[di], 0x1c) : 0; Add(g_want, "blank%d", type); At<const void*>(wantBlocks[0], 0x14) = &g_bankBlank[type]; }
            if (bump != -1) { int type = bi ? At<int>(graphics[bi], 0x1c) : 4; Add(g_want, "blank%d", type); At<const void*>(wantBlocks[0], 0x18) = &g_bankBlank[type]; }
            for (int b = 1; b < count; ++b) { At<void*>(wantBlocks[b], 0x14) = At<void*>(wantBlocks[0], 0x14); At<void*>(wantBlocks[b], 0x18) = At<void*>(wantBlocks[0], 0x18); }
            memcpy(wantPrimitive + 0x6c, stages, 12); At<int>(wantPrimitive, 0x7c) = kFrame; }
        CHECK(Function(0, 0, primitive, instance, stages, material, &already)); CHECK(already == equal);
        if (strcmp(g_log, g_want) || memcmp(primitive, wantPrimitive, sizeof primitive) || memcmp(blocks, wantBlocks, sizeof blocks)) { ++g_fails; printf("case %d: ran      %s\n   expected %s\n", k, g_log, g_want); }
    }
    CHECK(same > 1000 && done > 1000);
    printf(g_fails ? "00ba4a40_TEST FAIL\n" : "00ba4a40_TEST PASS\n");
    return g_fails ? 1 : 0;
}
