// Behaviour test for 0x00BA1110, on the object of its unit 0x00BA5260 -- RenderMeshPrimitiveBlocks: the normal blocks, then, if asked for, the degenerate ones; the push-buffer flag changes nothing.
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
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Unused")
#pragma comment(linker, "/alternatename:?DisablePixelShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DisableVertexShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EnablePixelShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EnableVertexShaders@CShaderRenderManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EndOcclusionTest@CEngineOcclusionManager@@QAEXK@Z=_Unused")
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPLightingManager@NEngineInternal@@3PAVCEngineLightingManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPOcclusionManager@NEngineInternal@@3PAVCEngineOcclusionManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPPrimitiveRenderer@NEngineInternal@@3PAVCEnginePrimitiveRenderer@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPPrimitiveRendererSharedData@NEngineInternal@@3PAVCEnginePrimitiveRendererSharedData@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPPrimitiveTypeInfo@NEngineInternal@@3PAVCEnginePrimitiveTypeInfo@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPScreenEffectOutlineGlow@NEngineInternal@@3PAVCEngineScreenEffectOutlineGlow@@A=_Unused")
#pragma comment(linker, "/alternatename:?GPShadowRenderer@NEngineInternal@@3PAVCEngineShadowRenderer@@A=_Unused")
#pragma comment(linker, "/alternatename:?GTopBitInByteTable@@3PAEA=_Unused")
#pragma comment(linker, "/alternatename:?GetBlankTexture@CGraphicDataBank@@QBEPBVCTexture@@W4ETextureType@1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetBlankTexture@CGraphicInfoFrame@@QBEPBVCTexture@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetComposedTexture@CEnginePrimitiveManagerMeshBase@@CIPBVCTexture@@AAJAAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@K_NPBVCGraphicDataBank@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetMesh@C3DMeshInfo@@QBE_NAAV?$CCountedPointer@$$CBVC3DMesh2@@@@KK@Z=_Unused")
#pragma comment(linker, "/alternatename:?InitialiseHiddenMaterials@CEngineInternalPrimitiveMorphInfo@@QAEXABVC3DMesh2@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z=_Unused")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?PrepareOcclusionTest@CEnginePrimitiveManagerOcclusionBase@@IAEXAAVCEngineInternalPrimitiveOcclusionBase@@W4ERenderPassType@@AAK@Z=_Unused")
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
// a render core and a device that write down what they are asked to do; the reference keeps its own record of bound textures
static char g_coreObject[0x3e00], g_shaderObject[0x1e0], g_deviceObject[4]; static void* g_slots[0x80]; static int g_bound[8], g_used;
extern "C" { void* g_core; void* g_shader; }
extern "C" long __stdcall SetTexture(void* device, unsigned long stage, void* texture) { CHECK(device == g_deviceObject); Add(g_log, "texture%lu,%ld", stage, (long)texture); return 0; }
extern "C" long __stdcall SetIndices(void* device, void* indices) { CHECK(device == g_deviceObject); Add(g_log, "indices%ld", (long)indices); return 0; }
extern "C" long __stdcall Draw(void* device, int type, int base, unsigned long low, unsigned long vertices, unsigned long start, unsigned long primitives) { CHECK(device == g_deviceObject); Add(g_log, "draw%d,%d,%lu,%lu,%lu,%lu", type, base, low, vertices, start, primitives); return 0; }
extern "C" void __fastcall Realise(void* states) { CHECK(states == g_coreObject); Add(g_log, "states"); }
#pragma comment(linker, "/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_g_core")
#pragma comment(linker, "/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_g_shader")
#pragma comment(linker, "/alternatename:?RealiseRenderState@CRenderStateManager@@QAEXXZ=@Realise@4")
static void WantTexture(int stage, const void* texture) { int id = texture ? *(const int*)texture : 0; if (g_bound[stage] != id) { g_bound[stage] = id; Add(g_want, "texture%d,%d", stage, id); } if (g_used < stage + 1) g_used = stage + 1; }
static char g_primitive[0x90], g_blocks[6][0x20], g_indexBuffer[0x10]; static int g_textures[8], g_stages[3];
static void Scene()
{
    g_core = g_coreObject; g_shader = g_shaderObject; At<void*>(g_coreObject, 0x3cf0) = g_deviceObject; At<void*>(g_shaderObject, 0x1d0) = g_coreObject; At<void*>(g_shaderObject, 0x1d4) = g_deviceObject; At<void*>(g_deviceObject, 0) = g_slots;
    for (int s = 0; s < 0x80; ++s) g_slots[s] = (void*)Unused; g_slots[0x104 / 4] = (void*)SetTexture; g_slots[0x1a0 / 4] = (void*)SetIndices; g_slots[0x148 / 4] = (void*)Draw; g_log[0] = g_want[0] = 0;
    g_used = Roll(4); At<int>(g_coreObject, 0x3cb8) = g_used; for (int s = 0; s < 8; ++s) { g_textures[s] = Roll(3); g_bound[s] = Roll(3); At<int>(g_coreObject, 0x3d00 + 4 * s) = g_bound[s]; }
    memset(g_primitive, 0x5A, sizeof g_primitive); memset(g_blocks, 0x5A, sizeof g_blocks); At<void*>(g_primitive, 0x34) = g_indexBuffer; At<int>(g_primitive, 0x40) = Roll(7); At<void*>(g_primitive, 0x44) = g_blocks[0]; At<int>(g_primitive, 0x58) = Roll(1000); At<int>(g_indexBuffer, 4) = 4000 + Roll(9); At<int>(g_indexBuffer, 0xc) = 99;
    g_stages[0] = Roll(4) - 1; g_stages[1] = Roll(4) - 1;
    for (int b = 0; b < 6; ++b) { At<int>(g_blocks[b], 0) = Roll(500); At<int>(g_blocks[b], 4) = Roll(5000); At<bool>(g_blocks[b], 8) = Roll(2) != 0; At<bool>(g_blocks[b], 9) = Roll(2) != 0; At<unsigned char>(g_blocks[b], 0xa) = (unsigned char)Roll(256);
        int d = Roll(9), u = Roll(9); At<void*>(g_blocks[b], 0x14) = d < 8 ? &g_textures[d] : 0; At<void*>(g_blocks[b], 0x18) = u < 8 ? &g_textures[u] : 0; }
}
static void WantDraw(char* block) { Add(g_want, "indices%d", At<int>(g_indexBuffer, 4)); Add(g_want, "states"); Add(g_want, "draw%d,0,0,%d,%d,%d", At<bool>(block, 8) ? 5 : 4, At<int>(g_primitive, 0x58), At<int>(block, 4), At<int>(block, 0)); }   // 5 strip, 4 list
static void WantIndexed() { for (int b = 0; b < At<int>(g_primitive, 0x40); ++b) { char* block = g_blocks[b]; if (At<bool>(block, 9)) continue; int change = At<unsigned char>(block, 0xa); if (change & 1) WantTexture(g_stages[0], At<void*>(block, 0x14)); if ((change & 2) && g_stages[1] != -1) WantTexture(g_stages[1], At<void*>(block, 0x18)); WantDraw(block); } }
static void WantDegenerate() { for (int s = 0; s < 2; ++s) if (g_stages[s] != -1) WantTexture(g_stages[s], 0); for (int b = 0; b < At<int>(g_primitive, 0x40); ++b) if (At<bool>(g_blocks[b], 9)) WantDraw(g_blocks[b]); }
static void Compare(int k) { bool bad = strcmp(g_log, g_want) != 0 || At<int>(g_coreObject, 0x3cb8) != g_used; for (int s = 0; s < 8; ++s) bad = bad || At<int>(g_coreObject, 0x3d00 + 4 * s) != g_bound[s]; if (bad) { ++g_fails; printf("case %d: ran      %s\n   expected %s\n", k, g_log, g_want); } }
extern "C" void __fastcall Function(void* primitive, void* stages, bool push_buffer, bool degenerate);
#pragma comment(linker, "/alternatename:@Function@16=?RenderMeshPrimitiveBlocks@CEnginePrimitiveManagerStaticMeshesBase@@SIXAAVC3DPrimitive2@@ABVC3DTextureStages@@_N2@Z")
int main()
{
    int long_ = 0;
    for (int k = 0; k < 20000 && g_fails < 5; ++k) { Scene(); if (g_stages[0] == -1) g_stages[0] = 0; bool degenerate = Roll(2) != 0; WantIndexed(); if (degenerate) WantDegenerate(); Function(g_primitive, g_stages, Roll(2) != 0, degenerate); Compare(k); long_ += strlen(g_want) > 100; }
    CHECK(long_ > 1000);
    printf(g_fails ? "00ba1110_TEST FAIL\n" : "00ba1110_TEST PASS\n");
    return g_fails ? 1 : 0;
}
