// CEnginePrimitiveManagerSprites::RenderSubPrimitive(CEngineSubPrimitiveBase& subPrimitive, ERenderPassType pass) -- render one sprite through the particle sprite-group manager inside a render-state capture block: vertex constant layout 5, the sprite's tracked render states (two texture stages from 0x01396DD0, z-enable from the sprite's ZBuffer bit, and four fixed states), the global lighting states, then RenderSingleSprite between two world-transform resets
// Leaf: ?RenderSubPrimitive@CEnginePrimitiveManagerSprites@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BAD2E0, length 912 bytes (body 0x38c + int3 padding), `ret 8` (virtual).
// Callees: CShaderRenderManager::SetVertexShaderConstantLayout(long) @ 0x0098B5E0 on the static shader manager @ 0x013BC470
//   (current layout +0x8, saved and restored by an inline frame object), CEngineLightingManager::UpdateGlobalLightingStates
//   @ 0x00B46C80 (global @ 0x01436E9C), CShaderRenderManager::ResetWorldTransform @ 0x00988290 (global @ 0x01436E14),
//   CEnginePrimitiveManagerParticleSpriteGroup::RenderSingleSprite @ 0x00BC04F0 (primitive manager 27 of GPPrimitiveTypeInfo 0x01436E84),
//   CRenderStateManager::RestoreCaptureBlock @ 0x00A05840.
// The render states go through the inline setters of engine/CRenderStateManager.h on GPRenderManager 0x01436E18.
// Sprite: ZBuffer is bit 6 of the flag byte +0x84.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLESPRITEGROUP
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_PARENTBASE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL
#define FABLE_RETAIL_CENGINEPRIMITIVETYPEINFO
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSPRITES_CLASS
#define FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERSPRITES
#include "fable_compiler.h"
#include "engine/CEngineInternalPrimitiveSprite.h"
#include "engine/CEnginePrimitiveManagerSprites.h"
#include "engine/CEnginePrimitiveManagerParticleSpriteGroup.h"
#include "engine/CEngineSubPrimitiveBase.h"
#include "engine/CEngineRenderEnums.h"
#include "engine/CEnginePrimitiveTypeInfo.h"
#include "engine/CEngineLightingManager.h"
#include "engine/CRenderManager.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CScopedVertexShaderConstantLayout.h"

namespace NEngineInternal {
extern CShaderRenderManager* GPShaderRenderManager;       // 0x01436E14
extern CRenderManager* GPRenderManager;                   // 0x01436E18
extern CEnginePrimitiveTypeInfo* GPPrimitiveTypeInfo;     // 0x01436E84
extern CEngineLightingManager* GPLightingManager;         // 0x01436E9C
}

// The shared SetZBufferWriteEnable gives `test esi,eax` at 0x00BAD4A0 where retail has `test eax,esi` (the known operand-order gap of
// CRenderStateManager::SetRenderState, see engine/CRenderStateManager.h), and the next three expansions
// follow it, so the four constant states are still set through a row-local view with the mask read into a local, as at HEAD.
struct CRenderManagerCoreView {                              // CRenderStateManager, for its private members
    unsigned char                          _pad0000[0x8];
    CRenderStateManager::CStateStackElement StateStack[0x400];   // +0x0008
    CRenderStateManager::CStateInfo*       StateUpdateList[0x200];   // +0x2008
    long                                   StateStackSize;      // +0x2808
    long                                   StateUpdateListSize; // +0x280C
    long                                   AllStatesListSize;   // +0x2810
    unsigned long                          CurrentBookmarkMask; // +0x2814
    unsigned char                          _pad2818[0x2854 - 0x2818];
    CRenderStateManager::CStateInfo        ZBufferWriteEnable;  // +0x2854
    unsigned char                          _pad2868[0x28b8 - 0x2868];
    CRenderStateManager::CStateInfo        AlphaBlendEnable;    // +0x28B8
    CRenderStateManager::CStateInfo        AlphaTestEnable;     // +0x28CC
    unsigned char                          _pad28e0[0x2944 - 0x28e0];
    CRenderStateManager::CStateInfo        FogEnable;           // +0x2944
};
static FABLE_FORCEINLINE void SetStateConst(CRenderStateManager::CStateInfo& state, unsigned long value, CRenderManagerCoreView* core)
{
    if (state.DesiredState != value) {
        unsigned long mask = core->CurrentBookmarkMask;
        if ((state.BookmarkMask & mask) == 0) {
            state.BookmarkMask |= mask;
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

void CEnginePrimitiveManagerSprites::RenderSubPrimitive(CEngineSubPrimitiveBase& subPrimitive, ERenderPassType pass)
{
    CEnginePrimitiveManagerParticleSpriteGroup* group =
        static_cast<CEnginePrimitiveManagerParticleSpriteGroup*>(NEngineInternal::GPPrimitiveTypeInfo->GetPrimitiveManager(27));
    CRenderStateScopedCaptureBlock capture;
    CScopedVertexShaderConstantLayout layout(5);
    NEngineInternal::GPRenderManager->SetTextureUVModeU(0, TEXTURE_UV_CLAMP);
    NEngineInternal::GPRenderManager->SetTextureUVModeV(0, TEXTURE_UV_CLAMP);
    NEngineInternal::GPRenderManager->SetZBufferEnable(static_cast<CEngineInternalPrimitiveSprite*>(subPrimitive.GetParentBase())->ZBuffer);
    SetStateConst(reinterpret_cast<CRenderManagerCoreView*>(NEngineInternal::GPRenderManager)->ZBufferWriteEnable, 0,
                  reinterpret_cast<CRenderManagerCoreView*>(NEngineInternal::GPRenderManager));   // SetZBufferWriteEnable(false)
    SetStateConst(reinterpret_cast<CRenderManagerCoreView*>(NEngineInternal::GPRenderManager)->AlphaBlendEnable, 1,
                  reinterpret_cast<CRenderManagerCoreView*>(NEngineInternal::GPRenderManager));   // SetAlphaBlendEnable(true)
    SetStateConst(reinterpret_cast<CRenderManagerCoreView*>(NEngineInternal::GPRenderManager)->AlphaTestEnable, 0,
                  reinterpret_cast<CRenderManagerCoreView*>(NEngineInternal::GPRenderManager));   // SetAlphaTestEnable(false)
    SetStateConst(reinterpret_cast<CRenderManagerCoreView*>(NEngineInternal::GPRenderManager)->FogEnable, 0,
                  reinterpret_cast<CRenderManagerCoreView*>(NEngineInternal::GPRenderManager));   // SetFogEnable(false)
    NEngineInternal::GPLightingManager->UpdateGlobalLightingStates();
    NEngineInternal::GPShaderRenderManager->ResetWorldTransform();
    group->RenderSingleSprite(subPrimitive, pass);
    NEngineInternal::GPShaderRenderManager->ResetWorldTransform();
}
