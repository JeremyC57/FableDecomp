// CEngineWeatherRenderer::RenderMist(const CEngineComponentRenderParams&) -- bind the mist volume texture on stages 0-3, the mist shaders, index and vertex buffers, upload the ten mist vertex-shader constants, set one render state, flush shader state and draw the mist quad
// NF151 (2026-11-20, q4541): the row-local CShaderRenderManager declaration respelled in place to ?ApplyPixelShader@CShaderRenderManager@@QAEXABVCPixelShader@@@Z (0x00988140; Ego_r.pdb 0x00AE47A0 + FableWin.pdb 0x030325A0: const CPixelShader&).
// NF127 (2026-11-20): the row-local CShaderRenderManager declarations respelled in place to ?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z (0x00988020; Ego_r.pdb 0x00AE4680 + FableWin.pdb 0x03031510: const CVertexShader&, bool).
// Leaf: ?RenderMist@CEngineWeatherRenderer@@AAEXABVCEngineComponentRenderParams@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B54310, length 1234 bytes (+ int3 padding), `ret 4` (params unused).
// Signature from Ego_r.pdb: ?RenderMist@CEngineWeatherRenderer@@AAEXABVCEngineComponentRenderParams@@@Z.
// Callees: CRenderStateManager::RestoreCaptureBlock @ 0x00A05840 (inline OpenCaptureBlock on 0x013CB508),
// CShaderRenderManager::ApplyPixelShader @ 0x00988140, ApplyVertexShader @ 0x00988020, SetUserVertexShaderConstant
// @ 0x00989B00, the inlined PrepareForRender(1) (SetVSConstants 0x0098B930, UpdatePixelShader 0x00988A20,
// UpdatePixelShaderConstants 0x00989BF0, UpdateAmbient 0x00989760, UpdateFogColour 0x009897C0, UpdateLightGlobals
// 0x0098A760, UpdateCombinedProjectionTransform 0x00988A50), CRenderManagerCore::RealiseRenderState @ 0x00A058C0,
// DrawCurrentBuffersAsIndexedTris @ 0x00A0AC60; D3D device slots SetTexture (+0x104), SetStreamSource (+0x190),
// SetIndices (+0x1a0).
// Globals: render-state manager 0x013CB508, shader manager 0x01436E14, render core 0x01436E18, mist parameter object
// 0x01436E9C (+0xd0 position, +0xdc scale), engine camera 0x01436EA0 (CMatrix3x4 at +0xe4), state value 0x01396FB8.
// Shape: the core inlines SetTexture (attached-texture cache +0x3d00, active stage count +0x3cb8, the landed
// AttachTextureToStage 0x009A0CF0 body), SetIndices (if/else arms so the device loads before the null test) and
// SetStreamSource (the landed CWaterPatchMesh::Render model). The mist-parameter global is read into a named local:
// with the global spelled at each use VC loads it first and swaps the fld/fmul of `height * scale`.
// NF45 (round 7): the render core 0x01436E18 is NEngineInternal::GPRenderManager (Ego_r.pdb / FableWin.pdb
//   ?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A, engine/CRenderManager.h; CRenderManagerCore at offset 0): the local
//   CRenderManagerCore / IDirect3DDevice9 / CBaseTextureView / CIndexBufferView / CVertexBufferView model is the shared class and its
//   Ego_r.pdb inlines AttachVolumeTextureToStage(stage, MistVolumeTexture) (repo VOLUMETEXTURE_INLINE: PD3DVolumeTexture +4, stage
//   cache +0x3D00, TextureStagesInUse +0x3CB8), SelectIndexBuffer(&MistIndexBuffer, 0) and SelectVertexBuffer(0, &MistVertexBuffer)
//   (repo FORCEINLINE_HELPERS), SetPolyCullMode(POLY_CULL_NONE) (+0x2890, D3DPolyCullModeTable[2] = 0x01396FB8), RealiseRenderState
//   0x00A058C0 and DrawCurrentBuffersAsIndexedTris 0x00A0AC60. The capture open / RestoreCaptureBlock pair on 0x013CB508 (both
//   exits) is a CRenderStateScopedCaptureBlock (repo SCOPED_FORCEINLINE; was a local CRenderStateManager on g_pRenderStateManager).
//   0x01436E9C is NEngineInternal::GPLightingManager (?GPLightingManager@NEngineInternal@@3PAVCEngineLightingManager@@A): the
//   "mist position / scale" at +0xD0..+0xDC are CEngineLightingManager::MistEffectColour R / G / B / A (engine/CEngineLightingManager.h;
//   was CMistParamsView on g_pMistParams). 0x01436EA0 is NEngineInternal::GPCamera: +0xE4 is CEngineCamera::InverseViewTransform
// Classes: CShaderRenderManager with its PrepareForRender, CEngineWeatherRenderer and CEngineWeatherSettings are the shared headers.
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CRENDERMANAGERCORE_VOLUMETEXTURE_INLINE
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_SCOPED_FORCEINLINE
#define FABLE_RETAIL_CENGINEWEATHERRENDERER
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_BUFFERS
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERRAIN
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERMIST_ONE
#define FABLE_RETAIL_CENGINEWEATHERSETTINGS_TAIL
#include "fable_compiler.h"
#include "engine/CVolumeTexture.h"
#include "engine/CRenderManager.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CVertexShader.h"
#include "engine/CEngineWeatherRenderer.h"
#include "engine/CEngineCamera.h"
#include "engine/CEngineLightingManager.h"
namespace NEngineInternal {
extern CRenderManager* GPRenderManager;               // 0x01436E18
extern CShaderRenderManager* GPShaderRenderManager;   // 0x01436E14
extern CEngineLightingManager* GPLightingManager;     // 0x01436E9C
extern CEngineCamera* GPCamera;                       // 0x01436EA0
}

void CEngineWeatherRenderer::RenderMist(const CEngineComponentRenderParams& params)
{
    CRenderStateScopedCaptureBlock capture_block;
    if (!MistVolumeTexture)
        return;
    NEngineInternal::GPRenderManager->AttachVolumeTextureToStage(0, MistVolumeTexture);
    NEngineInternal::GPRenderManager->AttachVolumeTextureToStage(1, MistVolumeTexture);
    NEngineInternal::GPRenderManager->AttachVolumeTextureToStage(2, MistVolumeTexture);
    NEngineInternal::GPRenderManager->AttachVolumeTextureToStage(3, MistVolumeTexture);
    NEngineInternal::GPShaderRenderManager->ApplyPixelShader(MistPixelShader);
    NEngineInternal::GPShaderRenderManager->ApplyVertexShader(MistVertexShader, false);
    NEngineInternal::GPRenderManager->SelectIndexBuffer(&MistIndexBuffer, 0);
    NEngineInternal::GPRenderManager->SelectVertexBuffer(0, &MistVertexBuffer);
    const CEngineLightingManager* lighting = NEngineInternal::GPLightingManager;
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(0, lighting->MistEffectColour_R, lighting->MistEffectColour_G, lighting->MistEffectColour_B,
                                         Settings.MistMaxAlpha * lighting->MistEffectColour_A);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(1, Settings.MistVertexSpan.X, Settings.MistVertexSpan.Y, Settings.MistVertexSpan.Z, 1.0f);
    const CMatrix3x4& view = reinterpret_cast<const CMatrix3x4&>(NEngineInternal::GPCamera->InverseViewTransform);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(2, view.E11, view.E21, view.E31, view.E41);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(3, view.E12, view.E22, view.E32, view.E42);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(4, view.E13, view.E23, view.E33, view.E43);
    float time_passed = Settings.MistTimePassed;
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(5, time_passed * Settings.WindVector.X, time_passed * Settings.WindVector.Y, time_passed * Settings.WindVector.Z, 0.0f);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(6, Settings.MistTextureSpan.X, Settings.MistTextureSpan.Y, Settings.MistTextureSpan.Z, 0.0f);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(7, Settings.MistVertexSpan2.X, Settings.MistVertexSpan2.Y, Settings.MistVertexSpan2.Z, 1.0f);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(8, Settings.MistVertexSpan3.X, Settings.MistVertexSpan3.Y, Settings.MistVertexSpan3.Z, 1.0f);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(9, Settings.MistVertexSpan4.X, Settings.MistVertexSpan4.Y, Settings.MistVertexSpan4.Z, 1.0f);
    NEngineInternal::GPRenderManager->SetPolyCullMode(POLY_CULL_NONE);
    NEngineInternal::GPShaderRenderManager->PrepareForRender(1);
    NEngineInternal::GPRenderManager->RealiseRenderState();
    NEngineInternal::GPRenderManager->DrawCurrentBuffersAsIndexedTris(0, 4, 0, 2);
}
