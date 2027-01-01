// Behaviour test for 0x00BA9CB0, on the object of its unit 0x00BA5260 -- GetAppropriateMipmap: from camera distance less radius, times texture stretch; nothing near or without a graphic gives 0; the size is limited to 1..255 and its top bit is the level.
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
#pragma comment(linker, "/alternatename:??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CShadowRendererSceneData@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ApplyPixelShader@CShaderRenderManager@@QAEXABVCPixelShader@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z=_Unused")
#pragma comment(linker, "/alternatename:?D3DAlphaBlendModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DAlphaFuncModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DPolyCullModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureFilterModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureMipMapModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureTransformModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?D3DTextureUVModeTable@CRenderStateManager@@0PAKA=_Unused")
#pragma comment(linker, "/alternatename:?DisablePixelShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DisableVertexShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EnablePixelShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EnableVertexShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EndOcclusionTest@CEngineOcclusionManager@@QAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPLightingManager@NEngineInternal@@3PAVCEngineLightingManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPOcclusionManager@NEngineInternal@@3PAVCEngineOcclusionManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPPrimitiveRenderer@NEngineInternal@@3PAVCEnginePrimitiveRenderer@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPPrimitiveTypeInfo@NEngineInternal@@3PAVCEnginePrimitiveTypeInfo@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPScreenEffectOutlineGlow@NEngineInternal@@3PAVCEngineScreenEffectOutlineGlow@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPShadowRenderer@NEngineInternal@@3PAVCEngineShadowRenderer@@A=_Unused")
#pragma comment(linker, "/alternatename:?GetBlankTexture@CGraphicDataBank@@QBEPBVCTexture@@W4ETextureType@1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetBlankTexture@CGraphicInfoFrame@@QBEPBVCTexture@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetComposedTexture@CEnginePrimitiveManagerMeshBase@@CIPBVCTexture@@AAJAAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@K_NPBVCGraphicDataBank@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetMesh@C3DMeshInfo@@QBE_NAAV?$CCountedPointer@$$CBVC3DMesh2@@@@KK@Z=_Unused")
#pragma comment(linker, "/alternatename:?InitialiseHiddenMaterials@CEngineInternalPrimitiveMorphInfo@@QAEXABVC3DMesh2@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z=_Unused")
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
#include <math.h>
extern "C" { void* g_shared; float g_zero = 0.0001f; unsigned char g_topBit[256]; }
#pragma comment(linker, "/alternatename:?GPPrimitiveRendererSharedData@NEngineInternal@@3PAVCEnginePrimitiveRendererSharedData@@A=_g_shared")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_zero")
#pragma comment(linker, "/alternatename:?GTopBitInByteTable@@3PAEA=_g_topBit")
extern "C" unsigned long __fastcall Function(const float* camera, const float* matrix, void* primitive, float scale, void* material, void* bank);
#pragma comment(linker, "/alternatename:@Function@24=?GetAppropriateMipmap@CEnginePrimitiveManagerMeshBase@@SIKABVC3DVector@@ABVCMatrix3x4@@ABVC3DPrimitive2@@MPBVC3DMeshMaterial@@PBVCGraphicDataBank@@@Z")
static float Real(float low, float high) { return low + (high - low) * ((float)Roll(32768) / 32768.0f); }
int main()
{
    static char primitive[0x90], material[0x30], bank[0x200], list[4][0x2c], shared[0x268]; int level[9] = {0}, near_ = 0, limits = 0, skipped = 0; g_shared = shared;
    for (int b = 1; b < 256; ++b) { int bit = 0; for (int v = b; v > 1; v >>= 1) ++bit; g_topBit[b] = (unsigned char)bit; } g_topBit[0] = 255;
    for (int k = 0; k < 40000 && g_fails < 5; ++k) {
        memset(bank, 0x5A, sizeof bank); memset(list, 0x5A, sizeof list); memset(primitive, 0x5A, sizeof primitive); memset(material, 0x5A, sizeof material); memset(shared, 0x5A, sizeof shared); At<void*>(bank, 0x1e0) = list[0]; At<void*>(bank, 0x1e4) = list[0] + sizeof list;
        float centre[3], camera[3], matrix[12], world[3]; int c, r, index = Roll(5) - 1, width = 1 << Roll(12); float scale = Real(0.1f, 4), radius = Real(0, 5), stretch = Roll(10) ? Real(0.001f, 2) : -1.0f, multiplier = Real(0.5f, 600);
        for (c = 0; c < 3; ++c) { centre[c] = Real(-20, 20); camera[c] = Real(-300, 300); } for (c = 0; c < 12; ++c) matrix[c] = Real(-2, 2);
        for (c = 0; c < 3; ++c) { world[c] = 0; for (r = 0; r < 3; ++r) world[c] += centre[r] * matrix[3 * r + c]; world[c] += matrix[9 + c]; }
        memcpy(primitive + 0xc, centre, 12); At<float>(primitive, 0x18) = radius; At<float>(primitive, 0x1c) = stretch; At<int>(material, 0x10) = index; At<float>(shared, 0xb0) = multiplier; if (index >= 0) At<unsigned short>(list[index], 6) = (unsigned short)width;
        double far_ = (sqrt(((double)camera[0] - world[0]) * (camera[0] - world[0]) + ((double)camera[1] - world[1]) * (camera[1] - world[1]) + ((double)camera[2] - world[2]) * (camera[2] - world[2])) - radius * scale) * stretch; int want = 0;
        if (fabs(far_) < 0.01) { ++skipped; continue; }
        if (far_ > 0 && index > 0) { double size = width / (multiplier / far_ * scale); double nearest = floor(size + 0.5); if (size > 0.9 && size < 256.1 && fabs(size - nearest) < 0.002 * (1 + size)) { ++skipped; continue; }   // too close to a whole number to tell by this arithmetic
            int whole = size > 255 ? 255 : size < 1 ? 1 : (int)size; limits += size > 255 || size < 1; while (whole > 1) { whole >>= 1; ++want; } ++level[want]; } else ++near_;
        unsigned long got = Function(camera, matrix, primitive, scale, material, bank); if (got != (unsigned long)want) { ++g_fails; printf("case %d: %lu, expected %d\n", k, got, want); }
    }
    for (int l = 0; l < 8; ++l) CHECK(level[l] > 200); CHECK(near_ > 1000 && limits > 1000 && skipped < 8000);
    printf(g_fails ? "00ba9cb0_TEST FAIL\n" : "00ba9cb0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
