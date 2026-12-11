// Executable test of the production row. The binary-linked mode uses its /O2 COFF object.
// Aligned storage holds the managers; device methods and out-of-line engine calls record their arguments.
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00bf4570.cpp"
#else
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_CSHADOWCLIPVOLUME_ORIGINAL_BOX_TEST_PASS32
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_CENGINECAMERA_CLIPWORLDSPACEBOUNDINGBOX_BOX
#define FABLE_RETAIL_CPLANE_ACCESSORS
#define FABLE_RETAIL_CENGINELANDSCAPEPATCH_RENDER_FOREGROUND_PASS32
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ORIGINAL_FORCED_SUCCESS_SCOPE_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ORIGINAL_CASTTOBASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_FRONT_PASS22
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_TEXTURE_BINDING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22
#define FABLE_RETAIL_PASS22_STATE_ORIGINAL_CAPTURE_STORE_SEQUENCE
#define FABLE_RETAIL_PASS22_RESOURCE_ORIGINAL_SPECIAL_MEMBERS
#define FABLE_RETAIL_CGRAPHICFRAMEDATA_ORIGINAL_TEXTURE_GET_PASS22
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CMATRIX3X4_DATA_UNION
#define FABLE_RETAIL_CRGBFLOATCOLOUR_ORIGINAL_FLOAT_CTORS
#define FABLE_RETAIL_CMATRIX3X4_ENUM_CTOR
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ORIGINAL_GETFRAME_POINTER_GUARD_PASS22
#define FABLE_RETAIL_CGRAPHICFRAME_RELEASEDATA
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ORIGINAL_TOUCHFRAME_POINTER_GUARD_PASS22
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETBANK_DIRECT
#define FABLE_RETAIL_CRESOURCEBANK_CURRENTFRAME_DIRECT
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CMANAGEDTEXTURE_TOUCHTEXTURE_GET
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_C4DVECTOR_INITIALISEFROMCOLOUR
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETSETTINGS
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_FOREGROUND_SHADERS
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CSHADOWCLIPVOLUME_CLIPBOUNDINGBOX
#define FABLE_RETAIL_CSHADOWRENDERERSCENEDATA_COPY
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_PEEKSCENEDATA
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SPOTLIGHT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETFADED_SHADOWGUARD
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETFADED_SHADOWGUARD_DIRECT
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_PEEKPRIMITIVECOLOURS
#define FABLE_RETAIL_CSHADERRENDERMANAGER_GETMAXIMUMLIGHTS
#define FABLE_RETAIL_CSHADERRENDERMANAGER_PSCONST_INDEX
#define FABLE_RETAIL_CENGINESHADOWRENDERER_SHADOWFUNC
#define FABLE_RETAIL_CENGINESHADOWRENDERER_SHADOWFUNC_CTOR
#define FABLE_RETAIL_CENGINEMAP_PEEK
#define FABLE_RETAIL_CSCOPEDSHADERSENABLE_FORCEINLINE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETUPSHADERSPOTLIGHT_NOARGS
#define FABLE_RETAIL_LANDSCAPE_BUILD_DEFAULT_SECTION_PASS28
#include "fable_compiler.h"
#include "fable_assert.h"
#include "engine/CDataInputStream.h"
#include "engine/CRenderManager.h"
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CScopedShadersEnable.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineLightingManager.h"
#include "engine/CEngineShadowRenderer.h"
#include "engine/CShadowRendererSceneData.h"
#include "engine/CShadowClipVolume.h"
#include "engine/CEnginePrimitiveThemeChannelDesc.h"
#include "engine/CGraphicInfo.h"
#include "engine/CGraphicFrame.h"
#include "engine/CMatrix3x4.h"
#include "engine/CRGBFloatColour.h"
#include "engine/C4DVector.h"
#include "engine/C3DVector.h"
#include "engine/C3DBoundingBox.h"
#include "engine/CEngineCamera.h"
#include "engine/CEngineMap.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
#include "engine/RenderStateEnums.h"
#include "engine/C3DBoundingBoxSSE.h"

namespace NEngineInternal {
    extern CRenderManager* GPRenderManager;                    // 0x01436E18
    extern CShaderRenderManager* GPShaderRenderManager;        // 0x01436E14
    extern CEngineLandscapeRenderer* GPLandscapeRenderer;      // 0x01436EA8
    extern CEngineLightingManager* GPLightingManager;          // 0x01436E9C
    extern CEngineShadowRenderer* GPShadowRenderer;            // 0x01436E60
    extern CEngineCamera* GPCamera;                            // 0x01436EA0
}

enum EForegroundRenderMode {                                   // FableWin.pdb W4EForegroundRenderMode@@ (global)
    FOREGROUND_RENDER_MODE_NULL = 0,
    FOREGROUND_RENDER_MODE_STANDARD = 1,
    FOREGROUND_RENDER_MODE_SPOT_LIGHT = 2,
    FOREGROUND_RENDER_MODE_SHADOWED = 3,
    FOREGROUND_RENDER_MODE_BUMP_SHADOWED = 4,
    FOREGROUND_RENDER_MODE_SPOT_SHADOWED = 5
};

#include "engine/CLandscapeLayerMesh.h"
#include "engine/CEngineLandscapeMap.h"

#endif
namespace NEngineInternal {
    CRenderManager* GPRenderManager;
    CShaderRenderManager* GPShaderRenderManager;
    CEngineLandscapeRenderer* GPLandscapeRenderer;
    CEngineLightingManager* GPLightingManager;
    CEngineShadowRenderer* GPShadowRenderer;
    CEngineCamera* GPCamera;
}

template<class T> struct Storage {
    unsigned long words[(sizeof(T) + sizeof(unsigned long) - 1) / sizeof(unsigned long)];
    T* clear() { memset(words, 0, sizeof(words)); return reinterpret_cast<T*>(words); }
};
template<class T> static T& field(void* address, unsigned int offset)
{
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(address) + offset);
}

extern "C" {
    unsigned long ShaderSingletonStorage[(sizeof(CShaderRenderManager) + 3) / 4];
}
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_ShaderSingletonStorage")
CRenderStateManager* CRenderStateCaptureBlock::StateManager;
void __fastcall CRenderStateCaptureBlock::SetStateManager(CRenderStateManager* manager) { StateManager = manager; }
unsigned long CRenderStateManager::D3DTextureUVModeTable[4] = {1,2,3,4};
unsigned long CRenderStateManager::D3DAlphaFuncModeTable[8] = {1,2,3,4,5,6,7,8};
unsigned long CRenderStateManager::D3DAlphaBlendModeTable[13] = {1,2,3,4,5,6,7,8,9,10,11,12,13};
long CEngineLandscapePatch::MappingDirectionToUVLocalisationTableIndexForU[] = {0,2,4};
long CEngineLandscapePatch::MappingDirectionToUVLocalisationTableIndexForV[] = {1,3,1};
C3DVector CEngineLandscapePatch::PositionToTextureUVTransformU[3];
C3DVector CEngineLandscapePatch::PositionToTextureUVTransformV[3];
bool GEnableSIMD;

static struct Observations {
    int restores, enableVS, enablePS, disableVS, disablePS, lights, setup, shadow, spot;
    int water, disableLights, draws, streamChanges, indexChanges, textureChanges, loads, errors;
    int selected[8], selections, pixels, vertices, illumination[8], updates;
    int baseUpdates, uUpdates, vUpdates, fadeConstants, worldTransforms;
    float baseY[8], baseZ[8], offsetU[8], offsetV[8];
} seen;
static CEngineLocalLightArray lights;
static Storage<CVertexShader> vertexStorage;
static CVertexShader* vertex;
static CEngineLandscapePatch* patch;
static CEngineLandscapeRenderer* landscape;
static CEngineCamera* camera;

void CRenderStateManager::RestoreCaptureBlock() {
    ++seen.restores;
    if (CurrentBookmarkMask != 2 || StateStackSize == 0 || StateStack[0].State != &BookmarkDummyState) ++seen.errors;
    CurrentBookmarkMask = 1;
    StateStackSize = 0;
}
void CShaderRenderManager::EnableVertexShaders() { ++seen.enableVS; VertexShadersEnabled = true; }
void CShaderRenderManager::EnablePixelShaders() { ++seen.enablePS; PixelShadersEnabled = true; }
void CShaderRenderManager::DisableVertexShaders() { ++seen.disableVS; VertexShadersEnabled = false; }
void CShaderRenderManager::DisablePixelShaders() { ++seen.disablePS; PixelShadersEnabled = false; }
CEngineLocalLightArray* CEngineLightingManager::GetLightsInArea(const C3DBoundingBox& box, long maximum, const CEnginePrimitiveThemeChannelDesc&) {
    ++seen.lights;
    if (&box != &patch->BoundingBox || maximum != 5) ++seen.errors;
    return &lights;
}
void CEngineLightingManager::SetupShaderPointLights(const CEngineLocalLightArray& list) { ++seen.setup; if (&list != &lights) ++seen.errors; }
void CEngineLightingManager::SetupShaderSpotLight() { ++seen.spot; }
void CEngineLightingManager::DisablePointLights() { ++seen.disableLights; }
void CEngineLightingManager::UpdateGlobalLightingStates() { seen.illumination[seen.updates++] = field<long>(this, 0xe8); }
CShadowRendererSceneData::CShadowRendererSceneData(const CShadowRendererSceneData& src) { memcpy(this, &src, sizeof(src)); }
void CEngineShadowRenderer::SetupShadowFuncRenderStates(long stage, const CColorBufferDepthPackParameters& params) {
    const long* words = reinterpret_cast<const long*>(&params);
    if (stage != 2 || words[0] != 4 || words[1] != 7 || words[2] != 5) ++seen.errors;
    ++seen.shadow;
}
void CShaderRenderManager::SetUserVertexShaderConstant(unsigned long index, const C4DVector& value) {
    if (index != 4 || &value != &landscape->GetSettings().ForegroundFadeTransform) ++seen.errors;
    ++seen.fadeConstants;
}
void CShaderRenderManager::SetWorldTransform(const CMatrix3x4& transform) {
    ++seen.worldTransforms;
    const float* matrix = reinterpret_cast<const float*>(&transform);
    const float expected[12] = {1,0,0,0,1,0,0,0,1,12,16,20};
    if (memcmp(matrix, expected, sizeof(expected))) ++seen.errors;
}
void CShaderRenderManager::SetUserVertexShaderConstant(unsigned long index, const C3DVector& v, float offset) {
    if (index == 1) {
        seen.baseY[seen.baseUpdates] = v.Y; seen.baseZ[seen.baseUpdates++] = v.Z;
        if (offset != 0 || v.X != 0) ++seen.errors;
    } else if (index == 2) seen.offsetU[seen.uUpdates++] = offset;
    else if (index == 3) seen.offsetV[seen.vUpdates++] = offset;
    else ++seen.errors;
}
static CVertexShader& selectShader(int mode, long count) {
    if (count != (long)lights.LightCount) ++seen.errors;
    seen.selected[seen.selections++] = mode;
    return *vertex;
}
CVertexShader& CEngineLandscapeRenderer::GetForegroundVertexShader(long n) { return selectShader(1,n); }
CVertexShader& CEngineLandscapeRenderer::GetForegroundSpotLightVertexShader(long n) { return selectShader(2,n); }
CVertexShader& CEngineLandscapeRenderer::GetForegroundShadowedVertexShader(long n) { return selectShader(3,n); }
CVertexShader& CEngineLandscapeRenderer::GetForegroundBumpShadowedVertexShader(long n) { return selectShader(4,n); }
CVertexShader& CEngineLandscapeRenderer::GetForegroundSpotShadowedVertexShader(long n) { return selectShader(5,n); }
void CShaderRenderManager::ApplyPixelShader(const CPixelShader&) { ++seen.pixels; }
void CShaderRenderManager::ApplyVertexShader(const CVertexShader& shader, bool flag) {
    ++seen.vertices; if (&shader != vertex || flag) ++seen.errors;
}
void CRenderManagerCore::DrawCurrentBuffersIndexed(unsigned long minIndex, unsigned long vertexCount, unsigned long first, unsigned long tris) {
    if (minIndex || first || vertexCount != 27 || tris != 9) ++seen.errors; ++seen.draws;
}
void CEngineLandscapePatch::RenderForegroundWater() { ++seen.water; }
static long __stdcall recordStream(void*, unsigned int stream, void*, unsigned int offset, unsigned int) {
    if (stream || offset) ++seen.errors; ++seen.streamChanges; return 0;
}
static long __stdcall recordIndices(void*, void*) { ++seen.indexChanges; return 0; }
static long __stdcall recordTexture(void*, unsigned long stage, void*) {
    if (stage > 3) ++seen.errors; ++seen.textureChanges; return 0;
}
void CGraphicInfoFrame::CFrameData::BeginLoading(unsigned long level, unsigned long flags) {
    if (level != 2 || flags) ++seen.errors; ++seen.loads;
}
bool CGraphicInfoFrame::InternalGetFrameForcedLoading(unsigned long) const { ++seen.errors; return false; }
void CGraphicFrameData::Uninitialise() { ++seen.errors; }
void CResource::ListRemove() { ++seen.errors; }
void CResource::ListInsert(CResource*, CResource*) { ++seen.errors; }
extern "C" void unexpectedFrameConstructor() { ++seen.errors; }
#pragma comment(linker, "/alternatename:??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z=_unexpectedFrameConstructor")
bool __fastcall GFAssertFailed(const char*, const char*, const char*, unsigned long) { ++seen.errors; return false; }
void CShaderRenderManager::UpdateWorldSpaceTextureTransform() { } void CShaderRenderManager::UpdateWorldSpaceLighting() { }
void CShaderRenderManager::UpdateWorldSpaceFogTransform() { } void CShaderRenderManager::UpdatePixelShaderConstants() { }
void CShaderRenderManager::UpdatePixelShader() { } void CShaderRenderManager::UpdateObjectSpaceTextureTransform() { }
void CShaderRenderManager::UpdateObjectSpaceLighting(unsigned long) { } void CShaderRenderManager::UpdateObjectSpaceFogTransform() { }
void CShaderRenderManager::UpdateLocalisedSphereMapping() { } void CShaderRenderManager::UpdateLightGlobals() { }
void CShaderRenderManager::UpdateFogColour() { } void CShaderRenderManager::UpdateCombinedProjectionTransform() { }
void CShaderRenderManager::UpdateCameraPos() { } void CShaderRenderManager::UpdateBoneTransform() { }
void CShaderRenderManager::UpdateAmbient() { } void CShaderRenderManager::ResetWorldTransform() { }
void CShaderRenderManager::SetVSConstants(long, const void*, unsigned long) { }
static Storage<CRenderManager> renderStore;
static Storage<CEngineCamera> cameraStore;
static Storage<CEngineLandscapeMap> mapStore;
static Storage<CEngineMap> worldStore;
static Storage<CEngineLandscapeRenderer> landscapeStore;
static Storage<CEngineLightingManager> lightingStore;
static Storage<CEngineShadowRenderer> shadowStore;
static Storage<CEngineLandscapePatch> patchStore;
static Storage<CGraphicInfoFrame> frameStore[2];
static Storage<CGraphicInfoFrame::CFrameData> fileFrameStore[2];
static Storage<CGraphicFrameData> imageStore[2];
static Storage<CGraphicInfo> graphicStore;
static Storage<CGraphicDataBank> bankStore;
static CLandscapeLayerMesh meshes[3];
static unsigned char levels[4] = {2,2,2,2};
static C4DVector constants[8];
static void* deviceSlots[119];
static void** device = deviceSlots;
static CGraphicInfoFrame* frames[2];
static CGraphicInfoFrame::CFrameData* frameFiles[2];
static CShadowClipVolume* receiver;
static const char* current;
static bool check(bool ok, int line) {
    if (!ok) printf("00bf4570_TEST FAIL %s line %d (errors %d, drawn %d, mode %d)\n",current,line,seen.errors,seen.draws,seen.selected[0]);
    return ok;
}
#define CHECK(expr) do { if (!check((expr),__LINE__)) return 1; } while (0)

static void setUp(const char* name) {
    using namespace NEngineInternal;
    current = name;
    memset(&seen,0,sizeof(seen));
    patch = patchStore.clear();
    patch->ForegroundCanDraw = true;
    patch->TexturesLoaded = patch->ForegroundNeeded = true;
    landscape = GPLandscapeRenderer = landscapeStore.clear();
    camera = GPCamera = cameraStore.clear();
    GPRenderManager = renderStore.clear();
    GPLightingManager = lightingStore.clear();
    GPShadowRenderer = shadowStore.clear();
    GPShaderRenderManager = &CShaderRenderManager::Get();
    memset(ShaderSingletonStorage,0,sizeof(ShaderSingletonStorage));
    // Original fields PSConstTable +0x3cc and CurrentTextureLODLevels +0x6a4.
    field<C4DVector*>(GPShaderRenderManager,0x3cc) = constants;
    field<unsigned char*>(landscape,0x6a4) = levels;
    field<CPixelShader*>(landscape,0x5a0) = reinterpret_cast<CPixelShader*>(constants);
    field<CPixelShader*>(landscape,0x5a4) = reinterpret_cast<CPixelShader*>(constants+1);
    CRenderStateCaptureBlock::SetStateManager(GPRenderManager);
    field<unsigned long>(GPRenderManager,0x2814) = 1;
    deviceSlots[65] = reinterpret_cast<void*>(recordTexture);
    deviceSlots[100] = reinterpret_cast<void*>(recordStream);
    deviceSlots[104] = reinterpret_cast<void*>(recordIndices);
    field<IDirect3DDevice9*>(GPRenderManager,0x3cf0) = reinterpret_cast<IDirect3DDevice9*>(&device);
    lights.LightCount = 3;
    vertex = vertexStorage.clear();
    C3DVector& pos = const_cast<C3DVector&>(GPCamera->PeekCameraPos());
    pos.X = 12; pos.Y = 16; pos.Z = 20;
    patch->Map = mapStore.clear();
    patch->Map->Map = worldStore.clear();
    const_cast<C3DVector&>(patch->BoundingBox.PeekMinCoord()).Initialise(16,24,32);
    const_cast<C3DVector&>(patch->BoundingBox.PeekMaxCoord()).Initialise(17,25,33);
    receiver = &field<CShadowRendererSceneData>(GPShadowRenderer,0xc).RecieverClipVolume;
    GEnableSIMD = false;
    memset(meshes,0,sizeof(meshes));
    CGraphicInfo* graphic = graphicStore.clear();
    // CGraphicInfoFrame::GraphicInfo and CGraphicInfo::Bank feed TouchFrame on resident textures.
    field<CGraphicDataBank*>(graphic,32) = bankStore.clear();
    for (int i=0;i<2;++i) {
        frames[i] = frameStore[i].clear();
        frameFiles[i] = fileFrameStore[i].clear();
        field<CGraphicInfo*>(frames[i],0xc) = graphic;
        field<CIVCountedPointeeBase*>(frames[i],8) = static_cast<CIVCountedPointeeBase*>(frameFiles[i]);
        field<CGraphicFrameData*>(frameFiles[i],0x1c) = imageStore[i].clear();
        field<unsigned long>(imageStore[i].words,0) = 1;
    }
    for (int k=0;k<3;++k) {
        meshes[k].VertexCount = 27;
        meshes[k].PolyCountIncDegenerates = 9;
        meshes[k].ForegroundTexture = frames[0];
        meshes[k].SelfIllumination = 0.25f;
    }
}
static bool finished(int draws) {
    return seen.draws == draws && seen.lights == 1 && seen.setup == 1 &&
        seen.water == 1 && seen.disableLights == 1 && seen.restores == 1 &&
        seen.fadeConstants == 1 && seen.worldTransforms == 1 &&
        field<unsigned long>(NEngineInternal::GPRenderManager,0x2814)==1 && seen.errors==0;
}
int main() {
    setUp("foreground disabled");
    patch->ForegroundCanDraw = false;
    patch->RenderForeground();
    CHECK(seen.restores==0 && seen.water==0 && seen.lights==0 && seen.enableVS==0);

    for (int flags=0;flags<4;++flags) {
        setUp("frustum rejection and saved shader flags");
        field<unsigned char>(ShaderSingletonStorage,0x390) = (unsigned char)(flags&1);
        field<unsigned char>(ShaderSingletonStorage,0x391) = (unsigned char)((flags>>1)&1);
        CPlane& plane = field<CPlane>(camera,0x1c0);
        plane.Normal.X = 1; plane.Distance = 2;
        patch->RenderForeground();
        CHECK(seen.restores==1 && seen.lights==0 && seen.water==0 && !seen.errors);
        CHECK(seen.enableVS==!(flags&1) && seen.disableVS==seen.enableVS);
        CHECK(seen.enablePS==!(flags&2) && seen.disablePS==seen.enablePS);
        CHECK(field<unsigned char>(ShaderSingletonStorage,0x390)==(flags&1));
        CHECK(field<unsigned char>(ShaderSingletonStorage,0x391)==((flags>>1)&1));
    }

    setUp("empty mesh list");
    patch->RenderForeground();
    CHECK(finished(0) && seen.streamChanges==1 && seen.indexChanges==1 && !seen.selections);

    for (int simd=0;simd<2;++simd) {
        setUp("outside shadow sphere, repeated mapping and render mode");
        GEnableSIMD = simd!=0;
        receiver->ClipToSphere = true;
        receiver->BoundingSphere.Center.Initialise(0,0,0);
        receiver->BoundingSphere.Radius = 1;
        patch->LayerMeshList = meshes; meshes[0].Next = &meshes[1];
        patch->RenderForeground();
        CHECK(finished(2) && seen.selections==1 && seen.selected[0]==1 && seen.shadow==0);
        CHECK(seen.uUpdates==1 && seen.vUpdates==1 && seen.offsetU[0]==2 && seen.offsetV[0]==3);
        CHECK(seen.illumination[0]==25 && seen.illumination[1]==25 && patch->ForegroundCanDraw);
    }

    setUp("shadowed, bump setting disabled");
    meshes[0].BumpMap=frames[1]; patch->LayerMeshList=meshes;
    patch->RenderForeground();
    CHECK(finished(1) && seen.shadow==1 && !seen.spot && seen.selected[0]==3 && !seen.baseUpdates);

    setUp("spot-shadow mode");
    field<ELightingManagerShadowMode>(NEngineInternal::GPLightingManager,0x4694)=(ELightingManagerShadowMode)2;
    patch->LayerMeshList=meshes; patch->RenderForeground();
    CHECK(finished(1) && seen.selected[0]==5 && seen.spot==1 && seen.shadow==1);

    setUp("bump and regular meshes, top and side basis");
    const_cast<CEngineLandscapeRenderer::CLandscapeSettings&>(landscape->GetSettings()).BumpMappingEnabled=true;
    patch->LayerMeshList=meshes; meshes[0].Next=&meshes[1]; meshes[1].Next=&meshes[2];
    meshes[0].BumpMap=meshes[1].BumpMap=frames[1];
    meshes[1].MappingDirection=meshes[2].MappingDirection=(LANDSCAPE_TEXTURE_MAPPING_DIRECTION)1;
    patch->RenderForeground();
    CHECK(finished(3) && seen.selections==2 && seen.selected[0]==4 && seen.selected[1]==3);
    CHECK(seen.baseUpdates==2 && seen.baseY[0]==1 && seen.baseZ[1]==-1);
    CHECK(seen.uUpdates==2 && seen.vUpdates==2 && seen.offsetU[1]==-2 && seen.offsetV[1]==-3);

    for (int bump=0;bump<2;++bump) {
        setUp("missing foreground or bump frame stops drawing");
        const_cast<CEngineLandscapeRenderer::CLandscapeSettings&>(landscape->GetSettings()).BumpMappingEnabled=true;
        patch->LayerMeshList=meshes; meshes[0].Next=&meshes[1]; meshes[0].BumpMap=frames[1];
        field<CGraphicFrameData*>(frameFiles[bump],0x1c)=0;
        patch->RenderForeground();
        CHECK(finished(0) && !patch->ForegroundCanDraw && seen.loads==1 && seen.updates==1);
    }
    printf("00bf4570_TEST PASS\n");
    return 0;
}
