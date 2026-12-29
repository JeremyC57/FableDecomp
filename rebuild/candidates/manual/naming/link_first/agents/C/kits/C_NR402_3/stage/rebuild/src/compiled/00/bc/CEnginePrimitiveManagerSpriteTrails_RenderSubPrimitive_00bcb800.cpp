// Leaf: ?RenderSubPrimitive@CEnginePrimitiveManagerSpriteTrails@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z
// Flags: 
// CEnginePrimitiveManagerSpriteTrails::RenderSubPrimitive(CEngineSubPrimitiveBase& subPrimitive, ERenderPassType pass) -- draw one sprite trail: inside a render-state capture block with vertex shaders on and pixel shaders off, apply the trail vertex shader and the global state block, set the fixed tracked states, then when the trail's graphic frame is available bind its texture to stage 0, set the texture-stage states, reset the world transform and render the trail
// PDB: Ego_r.pdb / FableWin.pdb; Ego_r's twin 0x00A81180 makes the same 17 calls in the same order (EnableVertexShaders, DisablePixelShaders,
//   ApplyVertexShader, the state-block vcall, CGraphicInfo::GetFrame, the texture vcall, ResetWorldTransform, RenderSpriteTrail,
//   CGraphicFrameData::Uninitialise, ..., RestoreCaptureBlock), `ret 8`; slot 5 of the class.
#define FABLE_RETAIL_CSCOPEDSHADERSENABLE_FORCEINLINE
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_PARENTBASE
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICINFO_GETFRAME
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINESTATEBLOCKS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CENGINESKYRENDERER_MOON_PASS30   // engine/CGraphicInfo.h: the inline CGraphicDataBank::GetGraphicFrameMipmap
#include "fable_compiler.h"
#include "engine/CEngineRenderEnums.h"
#include "engine/CEngineInternalPrimitiveSpriteTrail.h"
#include "engine/CEnginePrimitiveManagerSpriteTrails.h"
#include "engine/CEngineSubPrimitiveBase.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGraphicInfo.h"
#include "engine/CGraphicFrame.h"
#include "engine/CRenderManager.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CScopedShadersEnable.h"
#include "engine/CEngineStateBlocks.h"

namespace NEngineInternal {
extern CShaderRenderManager* GPShaderRenderManager;     // 0x01436E14
extern CRenderManager* GPRenderManager;                 // 0x01436E18
extern CEngineStateBlocks* GPEngineStateBlocks;         // 0x01436E90
extern CEngineResourceManager* GPResourceManager;       // 0x01436E98
}

void CEnginePrimitiveManagerSpriteTrails::RenderSubPrimitive(CEngineSubPrimitiveBase& subPrimitive, ERenderPassType pass)
{
    CEngineInternalPrimitiveSpriteTrail* trail = static_cast<CEngineInternalPrimitiveSpriteTrail*>(subPrimitive.GetParentBase());
    CRenderStateScopedCaptureBlock capture;
    CScopedShadersEnable shaders(true, false);
    NEngineInternal::GPShaderRenderManager->ApplyVertexShader(VertexShaderZSortedUnlit, false);
    NEngineInternal::GPEngineStateBlocks->AddSmoothAlphaMode.Apply();
    NEngineInternal::GPRenderManager->SetZBufferWriteEnable(false);
    NEngineInternal::GPRenderManager->SetPolyCullMode(POLY_CULL_NONE);
    CGraphicFrame frame;
    if (NEngineInternal::GPResourceManager->PeekGraphicBank((EGraphicBankNo)0)->GetGraphicFrameMipmap(frame, trail->GraphicIndex, trail->GraphicFrame, 0, 0)) {
        NEngineInternal::GPRenderManager->AttachTextureToStage(0, frame.GetTexture());
        NEngineInternal::GPRenderManager->SetTextureUVModeU(0, TEXTURE_UV_CLAMP);
        NEngineInternal::GPRenderManager->SetTextureUVModeV(0, TEXTURE_UV_CLAMP);
        NEngineInternal::GPShaderRenderManager->ResetWorldTransform();
        NEngineInternal::GPRenderManager->SetFogEnable(false);
        RenderSpriteTrail(*trail, true);
    }
}
