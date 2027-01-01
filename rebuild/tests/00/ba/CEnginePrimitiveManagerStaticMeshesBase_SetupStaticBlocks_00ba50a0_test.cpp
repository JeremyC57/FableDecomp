// Behaviour test for 0x00BA50A0, on the object of its unit 0x00BA5260 with the real texture getters -- SetupStaticBlocks: nothing to do when frame and stages are the recorded ones and there are no composite surfaces; blank textures when the stages ask for them; else as the
//   function without a morph, with the material of the caller for the first block and composed textures first.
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
#pragma comment(linker, "/alternatename:?RealiseRenderState@CRenderStateManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GTopBitInByteTable@@3PAEA=_Unused")
#pragma comment(linker, "/alternatename:?GPPrimitiveRendererSharedData@NEngineInternal@@3PAVCEnginePrimitiveRendererSharedData@@A=_Unused")
#pragma comment(linker, "/alternatename:?SetWorldTransform@CShaderRenderManager@@QAEXABVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetWorldTransform@CRenderManagerCore@@QAEXABVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_Unused")
#pragma comment(linker, "/alternatename:?ApplyPixelShader@CShaderRenderManager@@QAEXABVCPixelShader@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?GPPrimitiveTypeInfo@NEngineInternal@@3PAVCEnginePrimitiveTypeInfo@@A=_Unused")
#pragma comment(linker, "/alternatename:?D3DPolyCullModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DAlphaBlendModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureFilterModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureMipMapModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureUVModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureTransformModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?UpdateCameraPos@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateCombinedProjectionTransform@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ResetWorldTransform@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateLocalisedSphereMapping@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceLighting@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceLighting@CShaderRenderManager@@AAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?UpdateLightGlobals@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateFogColour@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateAmbient@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceFogTransform@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceFogTransform@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateObjectSpaceTextureTransform@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateWorldSpaceTextureTransform@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateBoneTransform@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdatePixelShaderConstants@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdatePixelShader@CShaderRenderManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetVSConstants@CShaderRenderManager@@AAEXJPBXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Unused")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?SetupOutlineFillStates@CEnginePrimitiveRenderUtil@@QAEXABVCEngineMeshEffectOutline@@M@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupOutlineStencilStates@CEnginePrimitiveRenderUtil@@QAEXABVCEngineMeshEffectOutline@@M@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupOutlineSmoothAlphaStencilMaskStates@CEnginePrimitiveRenderUtil@@QAEXABVCEngineMeshEffectOutline@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupOutlineSmoothFillStates@CEnginePrimitiveRenderUtil@@QAEXABVCEngineMeshEffectOutline@@M_NJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupDepthBufferTransform@CEngineScreenEffectOutlineGlow@@QAEXABVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GPScreenEffectOutlineGlow@NEngineInternal@@3PAVCEngineScreenEffectOutlineGlow@@A=_Unused")
#pragma comment(linker, "/alternatename:?SetupOutlineSmoothStencilStates@CEnginePrimitiveRenderUtil@@QAEXABVCEngineMeshEffectOutline@@M@Z=_Unused")
#pragma comment(linker, "/alternatename:?UpdateGlobalLightingStates@CEngineLightingManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetupShaderPointLights@CEngineLightingManager@@QAEXABVCEngineLocalLightArray@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVC3DVector@@M@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupShadowFuncRenderStates@CEngineShadowRenderer@@QAEXJABVCMatrix3x4@@ABUCColorBufferDepthPackParameters@1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GPShadowRenderer@NEngineInternal@@3PAVCEngineShadowRenderer@@A=_Unused")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKMMMM@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupShaderSpotLight@CEngineLightingManager@@QAEXABVCMatrix3x4@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GPLightingManager@NEngineInternal@@3PAVCEngineLightingManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?EndOcclusionTest@CEngineOcclusionManager@@QAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?StartOcclusionTest@CEngineOcclusionManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GPOcclusionManager@NEngineInternal@@3PAVCEngineOcclusionManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?PrepareOcclusionTest@CEnginePrimitiveManagerOcclusionBase@@IAEXAAVCEngineInternalPrimitiveOcclusionBase@@W4ERenderPassType@@AAK@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupStencilMask@CEnginePrimitiveRenderUtil@@QAEXPBVCEngineMeshEffect@@KW4ERenderPassType@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CShadowRendererSceneData@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:?D3DAlphaFuncModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?DisablePixelShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DisableVertexShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EnablePixelShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EnableVertexShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMesh@C3DMeshInfo@@QBE_NAAV?$CCountedPointer@$$CBVC3DMesh2@@@@KK@Z=_Unused")
#pragma comment(linker, "/alternatename:?InitialiseHiddenMaterials@CEngineInternalPrimitiveMorphInfo@@QAEXABVC3DMesh2@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVC4DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_Unused")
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
// the reference: what one request for a texture gives and which calls it makes
static bool g_loaded[10], g_hasRecord[10]; static void Known() { for (int i = 0; i < 10; ++i) { g_loaded[i] = i < 7; g_hasRecord[i] = i != 7 && i != 8; } }
static const void* Want(bool bump, int index, bool surfaces, long mipmap, bool load, bool& failed)
{
    if (index == 0) { Add(g_want, "blank%d", bump ? 4 : 0); return &g_bankBlank[bump ? 4 : 0]; }
    if (surfaces) { Add(g_want, "composed%d,%ld,%d", index, mipmap, bump); if (index % 3 == 0) return &g_composed[index][bump]; }
    if (index >= 10) { failed = true; return 0; }                                                          // only asked for as a diffuse texture
    if (!g_loaded[index]) {
        unsigned long flags = load ? 17 : 0; if (!g_hasRecord[index]) { Add(g_want, "make%d", index); g_hasRecord[index] = true; } Add(g_want, "begin%d,%ld,%lu", index, mipmap, flags);
        if (load) { Add(g_want, "force%d,%lu", index, flags); g_loaded[index] = g_forceWorks; }
        if (!g_loaded[index]) { if (bump) { Add(g_want, "frameblank%d", index); return &g_frameBlank[index]; } failed = true; return 0; } }
    return &g_own[index];
}
// primitive, blocks, materials, stages
static char g_primitive[0x90], g_primitiveWant[0x90], g_blocks[4][0x20], g_blocksWant[4][0x20], g_materials[4][0x30], g_mesh[0x90]; static long g_stages[3];
static void Scene()
{
    Bank(); Known(); memset(g_primitive, 0x5A, sizeof g_primitive); memset(g_mesh, 0x5A, sizeof g_mesh); memset(g_blocks, 0x5A, sizeof g_blocks); memset(g_materials, 0x5A, sizeof g_materials); memset(g_stages, 0x5A, sizeof g_stages); g_log[0] = g_want[0] = 0;
    At<int>(g_primitive, 0x40) = Roll(5); At<void*>(g_primitive, 0x44) = g_blocks[0]; At<void*>(g_mesh, 0x8c) = g_materials[0]; At<long>(g_stages, 0) = Roll(3) - 1; At<long>(g_stages, 4) = Roll(3) - 1; At<char>(g_stages, 8) = 0;
    for (int i = 0; i < 4; ++i) { At<unsigned char>(g_blocks[i], 0xa) = (unsigned char)(Roll(4) | Roll(2) * 0x80); At<void*>(g_blocks[i], 0x14) = &g_old[0]; At<void*>(g_blocks[i], 0x18) = &g_old[1]; At<int>(g_blocks[i], 0x1c) = Roll(4);
        At<int>(g_materials[i], 0x10) = Roll(12) ? Roll(10) : MISSING; At<int>(g_materials[i], 0x14) = Roll(10); }
    g_forceWorks = Roll(2) != 0; g_rendererObject[4] = (char)(Roll(3) == 0); memcpy(g_primitiveWant, g_primitive, sizeof g_primitive); memcpy(g_blocksWant, g_blocks, sizeof g_blocks);
}
static bool WantBlocks(const void* firstMaterial, bool surfaces, long mipmap, bool load)
{
    bool failed = false; long diffuse = At<long>(g_stages, 0), bump = At<long>(g_stages, 4); int count = At<int>(g_primitive, 0x40); load = load || g_rendererObject[4];
    for (int i = 0; i == 0 || i < count; ++i) { char* block = g_blocksWant[i]; void* material = i ? g_materials[At<int>(block, 0x1c)] : (void*)firstMaterial; int change = i ? At<unsigned char>(block, 0xa) : 3;
        if (change & 1) { if (diffuse != -1) At<const void*>(block, 0x14) = Want(false, At<int>(material, 0x10), surfaces, mipmap, load, failed); else if (i) failed = true; }
        if ((change & 2) && bump != -1) At<const void*>(block, 0x18) = Want(true, At<int>(material, 0x14), surfaces, mipmap, load, failed); }
    return !failed;
}
static void Compare(int k) { if (strcmp(g_log, g_want) || memcmp(g_blocks, g_blocksWant, sizeof g_blocks) || memcmp(g_primitive, g_primitiveWant, sizeof g_primitive)) { ++g_fails; printf("case %d: ran      %s\n   expected %s\n", k, g_log, g_want); }
    for (int i = 0; i < 10; ++i) if (g_made[i]) ::operator delete(g_made[i]); }
extern "C" bool __fastcall Function(void* self, void*, void* primitive, void* instance, void* stages, void* material, void* surfaces, long mipmap, bool* already);
#pragma comment(linker, "/alternatename:@Function@36=?SetupStaticBlocks@CEnginePrimitiveManagerStaticMeshesBase@@AAE_NAAVC3DPrimitive2@@AAVCEngineInternalPrimitiveStaticMesh@@AAVC3DTextureStages@@PBVC3DMeshMaterial@@PAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@JPA_N@Z")
static char g_surfaces[16];
extern "C" const void* __fastcall Composed(long& index, void* surfaces, unsigned long mipmap, bool bump, void* bank) { CHECK(surfaces == g_surfaces && bank == g_bank); Add(g_log, "composed%ld,%lu,%d", index, mipmap, bump); return index % 3 == 0 ? &g_composed[index][bump] : 0; }
#pragma comment(linker, "/alternatename:?GetComposedTexture@CEnginePrimitiveManagerMeshBase@@CIPBVCTexture@@AAJAAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@K_NPBVCGraphicDataBank@@@Z=@Composed@20")
int main()
{
    static char instance[0xa8], info[8], meshData[0x3d8], spare[0x30]; int failures = 0, good = 0, same = 0, blank = 0;
    for (int k = 0; k < 40000 && g_fails < 5; ++k) {
        Scene(); long mipmap = 1 + Roll(4); bool load = Roll(2) != 0, surfaces = Roll(2) != 0, useBlank = Roll(6) == 0, already = Roll(2) != 0;
        memset(instance, 0x5A, sizeof instance); At<unsigned long>(instance, 0xc) = (unsigned long)(Roll(0x80) | (load ? 0x80 : 0) | Roll(8) << 8); At<void*>(instance, 0x50) = info; At<void*>(info, 4) = meshData; At<void*>(meshData, 0x3d4) = g_bank; At<void*>(instance, 0xa4) = g_mesh;
        // the last stages and the last frame that the primitive remembers
        int near_ = Roll(6); At<long>(g_primitive, 0x6c) = At<long>(g_stages, 0) + (near_ == 1); At<long>(g_primitive, 0x70) = At<long>(g_stages, 4) + (near_ == 2); At<bool>(g_primitive, 0x74) = near_ == 3; At<int>(g_primitive, 0x7c) = kFrame - (near_ == 4);
        memset(spare, 0x5A, sizeof spare); At<int>(spare, 0x10) = Roll(10); At<int>(spare, 0x14) = Roll(10); At<bool>(g_stages, 8) = useBlank; bool want = true, wantAlready;
        if (useBlank) { At<int>(spare, 0x10) = At<int>(spare, 0x14) = 0; } memcpy(g_primitiveWant, g_primitive, sizeof g_primitive);
        if (useBlank) { ++blank; bool equal = near_ == 3; wantAlready = equal;                              // blank textures: the same test for "already done", then one pair of textures for all blocks
            if (!equal) { long diffuse = At<long>(g_stages, 0), bump = At<long>(g_stages, 4); if (diffuse != -1) { Add(g_want, "blank0"); At<void*>(g_blocksWant[0], 0x14) = &g_bankBlank[0]; } if (bump != -1) { Add(g_want, "blank4"); At<void*>(g_blocksWant[0], 0x18) = &g_bankBlank[4]; }
                for (int i = 1; i < At<int>(g_primitive, 0x40); ++i) { At<void*>(g_blocksWant[i], 0x14) = At<void*>(g_blocksWant[0], 0x14); At<void*>(g_blocksWant[i], 0x18) = At<void*>(g_blocksWant[0], 0x18); }
                At<int>(g_primitiveWant, 0x7c) = kFrame; At<long>(g_primitiveWant, 0x6c) = diffuse; At<long>(g_primitiveWant, 0x70) = bump; At<bool>(g_primitiveWant, 0x74) = true; } }
        else if (!surfaces && (near_ == 0 || near_ == 5)) { wantAlready = true; ++same; }
        else { wantAlready = false; want = WantBlocks(spare, surfaces, mipmap, load); want ? ++good : ++failures; }
        CHECK(Function(0, 0, g_primitive, instance, g_stages, spare, surfaces ? g_surfaces : 0, mipmap, &already) == want); CHECK(already == wantAlready);
        if (useBlank && memcmp(g_primitive + 0x75, g_primitiveWant + 0x75, 3)) memcpy(g_primitive + 0x75, g_primitiveWant + 0x75, 3);      // the unused bytes of the copied stages
        Compare(k);
    }
    CHECK(failures > 1000 && good > 1000 && same > 1000 && blank > 1000);
    printf(g_fails ? "00ba50a0_TEST FAIL\n" : "PASS_00ba50a0\n");
    return g_fails ? 1 : 0;
}
