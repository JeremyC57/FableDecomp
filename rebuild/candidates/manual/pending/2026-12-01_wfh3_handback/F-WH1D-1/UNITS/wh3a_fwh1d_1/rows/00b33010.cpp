// CEnginePrimitiveRenderer::Render(const CEngineComponentRenderParams& params) -- render one layer when the camera allows it: inside a render-state capture block, prepare the layer, then per layer either render every scene, flush the matching sub-primitive lists (with the outline-glow / shadow components around them where enabled) or draw the occlusion pass; finally flush list 0 (and list 1 on request) and finish the layer
// Leaf: ?Render@CEnginePrimitiveRenderer@@UAEXABVCEngineComponentRenderParams@@@Z
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Layout: engine/CEnginePrimitiveRenderer.h -- the method overrides the CEngineComponent base at +0x268 (this arrives adjusted, the body
//   works on this-0x268); CEnginePrimitiveRendererSharedData CurrentOcclusionLayer +0x78, OcclusionEnable +0xbd / OcclusionHierarchyEnable
//   +0xbe, SceneList +0x338 (retail STLport 12 bytes).
#include "fable_compiler.h"
// F568-4 (wfh1 WH1D, 2026-12-01): the row-local render-state capture view, the CEngineOcclusionRenderer stand-in, the CEngineSubPrimitiveRenderer
//   model and the CEngineScene model move onto their engine headers:
//   - engine/CRenderStateCaptureBlock.h: CRenderStateScopedCaptureBlock (ctor = CRenderStateManager::StartCaptureBlock on the static
//     CRenderStateCaptureBlock::StateManager 0x013CB508, dtor = RestoreCaptureBlock 0x00A05840): the open at 0x00B3302E..0x00B33058 and the
//     restore after PostRenderLayer. Needed anyway: CEngineShadowRenderer.h's members include it (one CRenderStateManager model).
//   - engine/CEngineShadowRenderer.h (_MEMBERS + the new decl-only _PEEKSCENEDATA_DECL): 0x01436E60 is NEngineInternal::GPShadowRenderer
//     (Ego_d.pdb; the landed 0x00BB3E80 binds it so); the layer-2 pass tests PeekRenderEnabled (+0x08) and PeekRenderingTechnique (+0x334),
//     then renders every scene's shadow buffer clipped to PeekSceneData().CasterClipVolume (0x00B330EE `call 0x00B38890 ; add eax,110h`).
//   - engine/CEngineSubPrimitiveRenderer.h (_ADD + _RENDERTYPE_PASS23 + the new _GETCOUNT_CLEARTYPE): RenderType 0x00B849F0, ClearType
//     0x00B847B0, GetCount 0x00B842B0 (Ego_r.pdb / FableWin.pdb) with the engine/CEngineRenderEnums.h ESubPrimitiveType enumerators;
//     0x01436E74 is NEngineInternal::GPSubPrimitiveRenderer (Ego_d.pdb; the landed 0x00BCA6B0 binds it so).
//   - engine/CEngineScene.h (the new _RENDERSCENE): RenderScene 0x00B93F40, RenderSceneShadowBuffer 0x00B94060 (was the stand-in
//     RenderOcclusion(long, const unsigned char (&)[0x130])), RenderSceneAndCheckVisibility 0x00B942A0.
//   The row-local CEnginePrimitiveRenderer kept here moved onto its engine header with F-WH1D-1 (below).
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_SCOPED_FORCEINLINE
#include "engine/CRenderStateCaptureBlock.h"
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_PEEKSCENEDATA_DECL
#include "engine/CEngineShadowRenderer.h"
namespace NEngineInternal { extern CEngineShadowRenderer* GPShadowRenderer; }   // 0x01436E60
// FAM13: 0x01436E3C is the outline-glow component (CEngine::Initialise 0x00B26360 stores `new CEngineScreenEffectOutlineGlow` there;
// ctor 0x00B891B0, RTTI .?AVCEngineScreenEffectOutlineGlow@@), not a water renderer: shared header, PeekRenderEnabled (+0x08).
#define FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW
#define FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW_OUTLINERENDERING
#include "engine/CEngineScreenEffectOutlineGlow.h"
namespace NEngineInternal { extern CEngineScreenEffectOutlineGlow* GPScreenEffectOutlineGlow; }   // 0x01436E3C ?GPScreenEffectOutlineGlow@NEngineInternal@@3PAVCEngineScreenEffectOutlineGlow@@A
// NF45 (round 7): 0x01436E38 is NEngineInternal::GPScreenEffectDisplacementRenderer (Ego_r.pdb / FableWin.pdb
//   ?GPScreenEffectDisplacementRenderer@NEngineInternal@@3PAVCEngineScreenEffectDisplacementRenderer@@A, engine header) and the four
//   calls are its pass brackets Begin/FinishDisplacementRendering and Begin/FinishDisplacementStencilRendering (overlay opt-in
//   DISPLACEMENTPASSES); was a local CEngineShadowRenderer (BeginShadows / EndShadows / BeginShadowCasters / EndShadowCasters) on
//   g_pShadowRenderer. The 0x01436E60 (GPShadowRenderer) read moved onto engine/CEngineShadowRenderer.h with F568-4 (above).
// NF95 (2026-11-19, q11254): 0x01436EA0 is NEngineInternal::GPCamera (Ego_d.pdb PUB32 ?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A;
//   the landed 0x00BCA6B0 / 0x00BB6450 bind it so); it was g_pLightingManager_01436ea0. The two scene calls it feeds are the PDB
//   CEngineScene::RenderSceneAndCheckVisibility 0x00B942A0 and RenderScene 0x00B93F40 (Ego_r.pdb 0x00A47270 / 0x00A46EA0, FableWin.pdb
//   0x02E1E7E0 / 0x02E1DB90; their landed self rows carry those leaves): layer, the camera by reference, the occlusion layer, a bool.
#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_DISPLACEMENTPASSES
#include "engine/CEngineScreenEffectDisplacementRenderer.h"
namespace NEngineInternal { extern CEngineScreenEffectDisplacementRenderer* GPScreenEffectDisplacementRenderer; }   // 0x01436E38
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADD
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_RENDERTYPE_PASS23
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_GETCOUNT_CLEARTYPE
#include "engine/CEngineSubPrimitiveRenderer.h"
namespace NEngineInternal { extern CEngineSubPrimitiveRenderer* GPSubPrimitiveRenderer; }   // 0x01436E74
class CEngineCamera;
namespace NEngineInternal { extern CEngineCamera* GPCamera; }   // 0x01436EA0
#define FABLE_RETAIL_CENGINESCENE_RENDERSCENE
#include "engine/CEngineScene.h"
#include "engine/CArray.h"
// F568-4 step one (wfh2 WH2F, 2026-12-01; RWH1D-2, T3 nf297): the row-local CEngineComponentRenderParams / CCamera view moves onto
//   engine/CEngineComponentRenderParams.h (Ego_r.pdb: Params +0 CEngineComponentParams*, RenderLayer +4 EEngineRenderLayer, RenderLayerFlags
//   +8). The camera-flags test is CEngineComponentParams::SceneFilterFlags +0x78 bit 0; the new _RENDERLAYER opt-in types RenderLayer as the
//   enum, so the three scene calls take it without a cast.
#define FABLE_RETAIL_CENGINECOMPONENTRENDERPARAMS_RENDERLAYER
#include "engine/CEngineComponentRenderParams.h"

// F-WH1D-1 (wfh3 WH3A, 2026-12-01; R520-2 / RWH2F-1): the row-local CEnginePrimitiveRenderer and its CEngineRendererBase view move onto
//   engine/CEnginePrimitiveRenderer.h (RTTI : CEnginePrimitiveRendererSharedData +0, CEngineComponent +0x268; sizeof 0x350):
//   - _MEMBERS: SceneList +0x338 (Ego_r.pdb; was Scenes);
//   - _PRERENDERLAYER (NF68): ?PreRenderLayer@CEnginePrimitiveRenderer@@QAEXW4EEngineRenderLayer@@@Z (Ego_r.pdb / FableWin.pdb; 0x00B32AD0's
//     self), so params.RenderLayer goes in with no cast (was PreRenderLayer(long));
//   - the new add-only _RENDER: the Render override, RenderNonsortedPrimitives (0x00B32610) and PostRenderLayer (0x00B32230);
//   - CEnginePrimitiveRendererSharedData _RENDERSETTINGS: CurrentOcclusionLayer +0x78 (EEngineOcclusionLayer: no cast left), OcclusionEnable
//     +0xBD, OcclusionHierarchyEnable +0xBE (Ego_r.pdb names; were LightIndexMode / ShadowsActive / SelfShadowing).
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_PRERENDERLAYER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_RENDER
#include "engine/CEnginePrimitiveRenderer.h"

void CEnginePrimitiveRenderer::Render(const CEngineComponentRenderParams& params)
{
    if (!(params.Params->SceneFilterFlags & 1))
        return;
    CRenderStateScopedCaptureBlock capture_block;
    PreRenderLayer(params.RenderLayer);
    switch (params.RenderLayer) {
    case 0x20:
        RenderNonsortedPrimitives();
        break;
    case 2:
        if (NEngineInternal::GPShadowRenderer->PeekRenderEnabled() &&
            NEngineInternal::GPShadowRenderer->PeekRenderingTechnique() != CEngineShadowRenderer::SHADOW_RENDERING_TECHNIQUE_NONE) {
            for (CEngineScene** it = SceneList.begin(); it != SceneList.end(); ++it) {
                CEngineScene* scene = *it;
                scene->RenderSceneShadowBuffer(params.RenderLayer, NEngineInternal::GPShadowRenderer->PeekSceneData().CasterClipVolume);
            }
        }
        break;
    case 0x80:
        if (NEngineInternal::GPScreenEffectOutlineGlow->PeekRenderEnabled()) {
            NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_OUTLINE_FILL, true);
            if (NEngineInternal::GPSubPrimitiveRenderer->GetCount(SUBPRIM_TYPE_OUTLINE_SMOOTH_FILL) > 0) {
                NEngineInternal::GPScreenEffectOutlineGlow->BeginOutlineRendering();
                NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_OUTLINE_SMOOTH_FILL, true);
                NEngineInternal::GPScreenEffectOutlineGlow->FinishOutlineRendering();
            }
        } else {
            NEngineInternal::GPSubPrimitiveRenderer->ClearType(SUBPRIM_TYPE_OUTLINE_FILL);
            NEngineInternal::GPSubPrimitiveRenderer->ClearType(SUBPRIM_TYPE_OUTLINE_SMOOTH_FILL);
        }
        break;
    case 0x100:
        if (NEngineInternal::GPScreenEffectOutlineGlow->PeekRenderEnabled()) {
            NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_OUTLINE_STENCIL_SMOOTH, true);
            NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_OUTLINE_STENCIL, true);
        } else {
            NEngineInternal::GPSubPrimitiveRenderer->ClearType(SUBPRIM_TYPE_OUTLINE_STENCIL_SMOOTH);
            NEngineInternal::GPSubPrimitiveRenderer->ClearType(SUBPRIM_TYPE_OUTLINE_STENCIL);
        }
        break;
    case 0x200:
        if (NEngineInternal::GPScreenEffectOutlineGlow->PeekRenderEnabled())
            NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_OUTLINE_ALPHA_STENCIL_MASK_SMOOTH, true);
        else
            NEngineInternal::GPSubPrimitiveRenderer->ClearType(SUBPRIM_TYPE_OUTLINE_ALPHA_STENCIL_MASK_SMOOTH);
        break;
    case 0x400:
        NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_STENCIL_MESHES, true);
        break;
    case 0x1000:
        NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_BOUNDING_VOLUME, true);
        break;
    case 0x40000:
        NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_POSTWATER_MESHES, true);
        break;
    case 0x8000000:
        if (NEngineInternal::GPSubPrimitiveRenderer->GetCount(SUBPRIM_TYPE_DISPLACEMENT_BUFFER) > 0) {
            if (NEngineInternal::GPScreenEffectDisplacementRenderer->BeginDisplacementRendering()) {
                NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_DISPLACEMENT_BUFFER, true);
                NEngineInternal::GPScreenEffectDisplacementRenderer->FinishDisplacementRendering();
            }
            NEngineInternal::GPSubPrimitiveRenderer->ClearType(SUBPRIM_TYPE_DISPLACEMENT_BUFFER);
        }
        break;
    case 0x10000000:
        if (NEngineInternal::GPSubPrimitiveRenderer->GetCount(SUBPRIM_TYPE_DISPLACEMENT_STENCIL) > 0) {
            NEngineInternal::GPScreenEffectDisplacementRenderer->BeginDisplacementStencilRendering();
            NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_DISPLACEMENT_STENCIL, true);
            NEngineInternal::GPScreenEffectDisplacementRenderer->FinishDisplacementStencilRendering();
            NEngineInternal::GPSubPrimitiveRenderer->ClearType(SUBPRIM_TYPE_DISPLACEMENT_STENCIL);
        }
        break;
    default:
        for (CEngineScene** it = SceneList.begin(); it != SceneList.end(); ++it) {
            CEngineScene* scene = *it;
            if ((params.RenderLayerFlags & 1) && OcclusionEnable)
                scene->RenderSceneAndCheckVisibility(params.RenderLayer, *NEngineInternal::GPCamera, CurrentOcclusionLayer, !OcclusionHierarchyEnable);
            else
                scene->RenderScene(params.RenderLayer, *NEngineInternal::GPCamera);
        }
        break;
    }
    NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_OPAQUE, true);
    if (params.RenderLayerFlags & 2)
        NEngineInternal::GPSubPrimitiveRenderer->RenderType(SUBPRIM_TYPE_ALPHA, true);
    PostRenderLayer();
}