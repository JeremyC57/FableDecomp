// CLandscapeBackgroundPatch::Render(bool) -- draw one background patch: pick the alpha-fade path when the foreground patch over it can
// draw (LOD band 1, not the default section), set clamp / mirror UV modes and the background pixel shader, fall back to the terrain
// procedural source texture (environment SeaTexture) when the patch has no texture of its own, apply the background (or background
// alpha) vertex shader, the fade transform and colour constants and the camera-centred world transform, draw the patch and its four
// bridge strips. Returns whether the alpha-fade path was taken.
// Leaf: ?Render@CLandscapeBackgroundPatch@@AAE_N_N@Z
//   (FableWin.pdb 0x02CDD710, Ego_r.pdb 0x009C8030). Retail 0x00BE6F70, 2654 bytes, `ret 4`.
// Statement order, locals, the five ASSERTs and the for-scope idiom follow FableWin.pdb's debug build of this function (0x02CDD710).
// Inferred: the second vertex-shader constant is spelled CRGBFloatColour(0, 0, 0, 1) (retail stores 0, 0, 0, 1.0 at 0x00BE7651; FableWin
// passes CRGBFloatColour(Parent->PeekMap()->PeekDebugColour()), and retail's CEngineLandscapeMap has no DebugColour member).
// Fitted (agent FAB2): of the header opt-ins that select code-identical inline bodies for the GetFrame expansion, this row leaves
// FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22 and FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME undefined (the default CArray
// indexer; GetFrame's touch block written in line). The bytes are the same with or without them except at 0x00BE7412: the c2 symbol
// numbers of the SetTextureUVModeV(0, WRAP) expansion's two bookmark-mask loads decide which is loaded first and which is the `or`
// destination, and only this set gives retail's `mov edx,[eax+2814h] ; mov esi,[ecx+8]` (measured in c2.dll, README of the run).
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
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
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_TERRAIN_ACCESSORS_PASS30
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_TERRAINPROCEDURALSOURCE
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENVIRONMENTDEF_PARENT
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETSETTINGS
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_BACKGROUND_SHADERS
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_RENDER
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_BACKGROUND_VERTEX_HELPERS_PASS28
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_CRENDERMANAGERCORE_DRAWINDEXED_TEXTURES
#define FABLE_RETAIL_CRENDERMANAGERCORE_DRAWASINDEXEDTRIS_TEXTURES
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#include "fable_compiler.h"
#include "fable_assert.h"
#include "engine/CDataInputStream.h"
#include "engine/CRenderManager.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CEnvironmentDef.h"
#include "engine/CGraphicInfo.h"
#include "engine/CGraphicFrame.h"
#include "engine/CMatrix3x4.h"
#include "engine/CRGBFloatColour.h"
#include "engine/C4DVector.h"
#include "engine/CEngineCamera.h"
#include "engine/CLandscapeBackgroundTreeNode.h"
#include "engine/CLandscapeBackgroundPatch.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
namespace NEngineInternal {
    extern CEngineResourceManager* GPResourceManager;          // 0x01436E98
    extern const CEnvironmentDef* GPEnvironmentDef;            // 0x01436E24
    extern CRenderManager* GPRenderManager;                    // 0x01436E18
    extern CShaderRenderManager* GPShaderRenderManager;        // 0x01436E14
    extern CEngineLandscapeRenderer* GPLandscapeRenderer;      // 0x01436EA8
    extern CEngineCamera* GPCamera;                            // 0x01436EA0
}

// CEngineLandscapePatch / CEngineLandscapeMap have no shared header outside _quarantine/ (ruling RN-FIX1-1 option (a)): the members this
// row reads, at their retail offsets (Ego_r.pdb layout; retail CEngineLandscapeMap is 4 bytes shorter after the texture palette).
class CEngineLandscapePatch {                                   // Ego_r.pdb, retail 72 bytes
public:
    // FableWin.pdb ?CanDrawForeground@CEngineLandscapePatch@@QAE_NXZ (0x02CDE1D0, `shr al,2 ; and al,1`); inline in retail.
    bool CanDrawForeground() { return ForegroundCanDraw; }
    void* __vftable;                                            // +0x00
    unsigned char _pad04[0x3c - 0x04];                          // +0x04 CMovableResource / Map .. BoundingBox, MapX, MapY
    bool TexturesLoaded : 1;                                    // +0x3c
    bool HasForegroundVB : 1;
    bool ForegroundCanDraw : 1;
    bool InForegroundRange : 1;
    bool ForegroundNeeded : 1;
    unsigned char _pad3d[0x48 - 0x3d];                          // +0x40 LoadingPatch
};
FABLE_STATIC_ASSERT(sizeof(CEngineLandscapePatch) == 72);
class CEngineLandscapeMap {
public:
    // FableWin.pdb ?GetPatch@CEngineLandscapeMap@@QAEPAVCEngineLandscapePatch@@JJ@Z (0x02CDE220); inline in retail.
    CEngineLandscapePatch* GetPatch(long x, long y)
    {
        if (!Patches)
            return 0;
        FABLE_RETAIL_ASSERT(x >= 0 && y >= 0 && x < PatchGridWidth && y < PatchGridHeight);
        return &Patches[y * PatchGridWidth + x];
    }
    void* __vftable;                                            // +0x00
    CLandscapeBackgroundTreeNode* PatchTree;                    // +0x04
    CEngineLandscapePatch* Patches;                             // +0x08
    long PatchGridWidth;                                        // +0x0c
    long PatchGridHeight;                                       // +0x10
};

bool CLandscapeBackgroundPatch::Render(bool withOcclusion)
{
    bool drew_alpha = false;
    if (PolyCountIncDegenerates == 0)
        return drew_alpha;
    CEngineLandscapePatch* foreground_patch = 0;
    bool alpha_fade = false;
    if (!IsDefaultSection && LODBand == 1) {
        FABLE_RETAIL_ASSERT(Width <= 16);
        FABLE_RETAIL_ASSERT(Height <= 16);
        foreground_patch = Parent->PeekMap()->GetPatch(MapX >> 4, MapY >> 4);
        if (foreground_patch && foreground_patch->CanDrawForeground()) {
            alpha_fade = true;
            drew_alpha = true;
        }
    }
    CRenderStateScopedCaptureBlock capture;
    FABLE_RETAIL_ASSERT(VertexBuffer);
    FABLE_RETAIL_ASSERT(IndexBuffer);
    const CTexture* texture = Texture;
    NEngineInternal::GPRenderManager->SetTextureUVModeU(0, TEXTURE_UV_MIRROR);
    NEngineInternal::GPRenderManager->SetTextureUVModeV(0, TEXTURE_UV_CLAMP);
    NEngineInternal::GPRenderManager->SetTextureUVModeU(1, TEXTURE_UV_CLAMP);
    NEngineInternal::GPRenderManager->SetTextureUVModeV(1, TEXTURE_UV_CLAMP);
    NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPLandscapeRenderer->GetBackgroundPixelShader());
    if (!texture) {
        CGraphicFrame frame;
        NEngineInternal::GPResourceManager->GetTerrainProceduralSourceTexture(NEngineInternal::GPEnvironmentDef->SeaTexture)->GetFrame(frame, 0, 1);
        texture = frame.GetTexture();
        NEngineInternal::GPRenderManager->SetTextureUVModeU(0, TEXTURE_UV_WRAP);
        NEngineInternal::GPRenderManager->SetTextureUVModeV(0, TEXTURE_UV_WRAP);
    }
    if (alpha_fade) {
        NEngineInternal::GPShaderRenderManager->ApplyVertexShader(NEngineInternal::GPLandscapeRenderer->GetBackgroundAlphaVertexShader(), false);
        NEngineInternal::GPRenderManager->SetSourceAlphaBlendMode(ALPHA_BLEND_SRC_ALPHA);
        NEngineInternal::GPRenderManager->SetDestAlphaBlendMode(ALPHA_BLEND_ZERO);
        NEngineInternal::GPRenderManager->SetAlphaBlendEnable(true);
    } else {
        NEngineInternal::GPShaderRenderManager->ApplyVertexShader(NEngineInternal::GPLandscapeRenderer->GetBackgroundVertexShader(), false);
    }
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(0, NEngineInternal::GPLandscapeRenderer->GetSettings().BackgroundFadeTransform);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(1, CRGBFloatColour(0.0f, 0.0f, 0.0f, 1.0f));
    CMatrix3x4 transform(MATRIX34_INIT_IDENTITY);
    transform.SetTranslateOnly(NEngineInternal::GPCamera->PeekCameraPos());
    NEngineInternal::GPShaderRenderManager->SetWorldTransform(transform);
    NEngineInternal::GPRenderManager->SetSpecularEnable(false);
    NEngineInternal::GPRenderManager->SetZBufferWriteEnable(true);
    NEngineInternal::GPRenderManager->SelectVertexBuffer(0, VertexBuffer);
    NEngineInternal::GPRenderManager->SelectIndexBuffer(IndexBuffer, 0);
    NEngineInternal::GPShaderRenderManager->PrepareForRender(0x215);
    NEngineInternal::GPRenderManager->DrawCurrentBuffersIndexed(&texture, 1, 0, VertexCount, 0, PolyCountIncDegenerates);
    if (0) ; else for (long i = 0; i < 4; ++i) {
        if (BridgeVertexBuffers[i]) {
            FABLE_RETAIL_ASSERT(BridgeIndexBuffers[i]);
            NEngineInternal::GPRenderManager->SelectVertexBuffer(0, BridgeVertexBuffers[i]);
            NEngineInternal::GPRenderManager->SelectIndexBuffer(BridgeIndexBuffers[i], 0);
            NEngineInternal::GPRenderManager->DrawCurrentBuffersAsIndexedTris(&texture, 1, 0,
                BridgeVertexBuffers[i]->GetSize() / BridgeVertexBuffers[i]->GetStride(), 0, BridgePolyCount[i]);
        }
    }
    return drew_alpha;
}
