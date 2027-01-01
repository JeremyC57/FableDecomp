// CEngineWaterRenderer::RenderBackground(const float time) -- bind the water bump map on stages 0/1 and the environment map on stage 2 with their UV modes, pick the high-end or low-end background shaders, upload the four water bone matrices and either the bump constant (high end) or the low-end colour pixel constants, then draw the alphaed and the opaque background patch lists
// Leaf: ?RenderBackground@CEngineWaterRenderer@@AAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B76BC0, length 1965 bytes (+ int3 padding), `ret 4`.
// Signature from Ego_r.pdb: ?RenderBackground@CEngineWaterRenderer@@AAEXM@Z.
// Callees: CRenderStateManager::RestoreCaptureBlock @ 0x00A05840 (the capture block of engine/CRenderStateCaptureBlock.h);
//   CShaderRenderManager::ApplyVertexShader @ 0x00988020, ApplyPixelShader @ 0x00988140, SetUserVertexShaderConstant @ 0x00989B00,
//   SetBoneTransform @ 0x0098A7F0, BoneMatrices.resize @ 0x00B7EDF0, the inline SetPixelShaderConstant and PrepareForRender(0x604);
//   CEngineWaterRenderer::RenderBackgroundList @ 0x00B6E260.
// Unit: SetupBackgroundShaderConstantsAndFog 0x00B7F0F0 stands in this file, and its row includes this one. RenderBackground has it in place and reads the same two
//   function-local statics. The PDB line records put it in engine_water_renderer_inline.hpp 588-615. FABLE_FORCEINLINE: with plain inline, or as an ordinary
//   function, VC7.1 calls it here (1289 bytes, Fable.exe 1965).
// Globals: the statics light_dot 0x01437898 (0.8, 0.8, 0, 0; guard bit 1) and colour 0x01437888 (0, 0.4, 0.8, 1; guard bit 2), guard word 0x014378A8. Names and types:
//   Ego_r.pdb, where colour stands 16 bytes before light_dot, as in Fable.exe.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // 0x00B7EDF0 as in Fable.exe
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_PASS22_WATER_ORIGINAL_COMPLETE_OWNER   // engine/CEngineWaterRenderer.h: the class with its private Set.../Setup... members
#define FABLE_RETAIL_CENGINEWATERRENDERER
#define FABLE_RETAIL_CENGINEWATERSETTINGS_TYPED
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_PEEKGLOBALDIFFUSE
#include "fable_compiler.h"
#include "engine/CRenderManager.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CEngineWaterRenderer.h"
#include "engine/CEngineLightingManager.h"
#include "engine/CRGBFloatColour.h"

namespace NEngineInternal {
extern CShaderRenderManager* GPShaderRenderManager;     // 0x01436E14
extern CRenderManager* GPRenderManager;                 // 0x01436E18
extern CEngineLightingManager* GPLightingManager;       // 0x01436E9C
}

FABLE_FORCEINLINE bool CEngineWaterRenderer::SetBackgroundTexturesAndUVModes()
{
    NEngineInternal::GPRenderManager->AttachTextureToStage(0, WaterBumpMap);
    NEngineInternal::GPRenderManager->SetTextureUVModeU(0, TEXTURE_UV_WRAP);
    NEngineInternal::GPRenderManager->SetTextureUVModeV(0, TEXTURE_UV_WRAP);
    NEngineInternal::GPRenderManager->AttachTextureToStage(1, WaterBumpMap);
    NEngineInternal::GPRenderManager->SetTextureUVModeU(1, TEXTURE_UV_WRAP);
    NEngineInternal::GPRenderManager->SetTextureUVModeV(1, TEXTURE_UV_WRAP);
    NEngineInternal::GPRenderManager->AttachTextureToStage(2, EnvironmentMap);
    NEngineInternal::GPRenderManager->SetTextureUVModeU(2, TEXTURE_UV_MIRROR);
    NEngineInternal::GPRenderManager->SetTextureUVModeV(2, TEXTURE_UV_CLAMP);
    return true;
}

// The shared SetAlphaBlendEnable loads the manager's mask before the state's at 0x00B77290, retail the other way round (the known gap of
// CRenderStateManager::SetRenderState, see engine/CRenderStateManager.h), so this one state is still set through a row-local view
// with the state's mask read into a local, as at HEAD.
struct CRenderManagerCoreView {                              // CRenderStateManager, for its private members
    unsigned char                          _pad0000[0x8];
    CRenderStateManager::CStateStackElement StateStack[0x400];   // +0x0008
    CRenderStateManager::CStateInfo*       StateUpdateList[0x200];   // +0x2008
    long                                   StateStackSize;      // +0x2808
    long                                   StateUpdateListSize; // +0x280C
    long                                   AllStatesListSize;   // +0x2810
    unsigned long                          CurrentBookmarkMask; // +0x2814
    unsigned char                          _pad2818[0x28b8 - 0x2818];
    CRenderStateManager::CStateInfo        AlphaBlendEnable;    // +0x28B8
};
static FABLE_FORCEINLINE void SetStateStateMaskFirst(CRenderStateManager::CStateInfo& state, unsigned long value, CRenderManagerCoreView* core)
{
    if (state.DesiredState != value) {
        unsigned long stateMask = state.BookmarkMask;
        if ((core->CurrentBookmarkMask & stateMask) == 0) {
            state.BookmarkMask = stateMask | core->CurrentBookmarkMask;
            core->StateStack[core->StateStackSize].State = &state;
            core->StateStack[core->StateStackSize].Value = state.DesiredState;
            ++core->StateStackSize;
        }
        state.DesiredState = value;
        if (!state.DirtyListFlag) {
            state.DirtyListFlag = true;
            core->StateUpdateList[core->StateUpdateListSize] = &state;
            ++core->StateUpdateListSize;
        }
    }
}

FABLE_FORCEINLINE void CEngineWaterRenderer::SetupBackgroundShaderConstantsAndFog()
{
    NEngineInternal::GPShaderRenderManager->SetBoneMatrixCount(4);
    NEngineInternal::GPShaderRenderManager->SetBoneTransform(0, Settings.OtherBackgroundShaderVars);
    NEngineInternal::GPShaderRenderManager->SetBoneTransform(1, Settings.ShoreLookupMaskMatrix);
    NEngineInternal::GPShaderRenderManager->SetBoneTransform(2, Settings.ShoreLookupMaskMatrixForBounds);
    NEngineInternal::GPShaderRenderManager->SetBoneTransform(3, Settings.ShoreLookupMaskMatrix2);
    if (HighendWaterEnabled) {
        float factor = WaterBumpFactor * Settings.BumpMatFactor;
        NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(3, factor, 0.0f, factor * -0.5f, 1.0f);
    } else {
        static C4DVector light_dot(0.8f, 0.8f, 0.0f, 0.0f);
        static CRGBFloatColour colour(0.0f, 0.4f, 0.8f, 1.0f);
        CRGBFloatColour modulated = colour * NEngineInternal::GPLightingManager->PeekGlobalDiffuseColour();
        NEngineInternal::GPShaderRenderManager->SetPixelShaderConstant(5, light_dot);
        NEngineInternal::GPShaderRenderManager->SetPixelShaderConstant(6, C4DVector(modulated));
    }
    NEngineInternal::GPShaderRenderManager->PrepareForRender(0x604);
}

void CEngineWaterRenderer::RenderBackground(const float time)
{
    CRenderStateScopedCaptureBlock capture;
    if (SetBackgroundTexturesAndUVModes()) {
        if (HighendWaterEnabled) {
            NEngineInternal::GPShaderRenderManager->ApplyVertexShader(BackgroundVertexShader, false);
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(BackgroundPixelShader);
        } else {
            NEngineInternal::GPShaderRenderManager->ApplyVertexShader(WaterBackgroundLowEndVertexShader, false);
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(WaterLowEndPixelShader);
        }
        SetupBackgroundShaderConstantsAndFog();
        RenderBackgroundList(AlphaedBackgroundRenderList, time);
        SetStateStateMaskFirst(reinterpret_cast<CRenderManagerCoreView*>(NEngineInternal::GPRenderManager)->AlphaBlendEnable, 0,
                               reinterpret_cast<CRenderManagerCoreView*>(NEngineInternal::GPRenderManager));   // SetAlphaBlendEnable(false)
        NEngineInternal::GPRenderManager->SetAlphaTestEnable(false);
        RenderBackgroundList(BackgroundRenderList, time);
    }
}
