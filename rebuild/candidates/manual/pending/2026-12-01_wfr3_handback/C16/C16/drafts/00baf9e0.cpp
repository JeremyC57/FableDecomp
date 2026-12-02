// CEnginePrimitiveManagerSprites::RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer, CEngineSubPrimitiveChain&) -- nothing when the
//   manager is disabled (0), else render the sprite primitive (0x00BADE40) and report its sub-primitives queued (2)
// Leaf: ?RenderPrimitive@CEnginePrimitiveManagerSprites@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BAF9E0, `ret 0Ch` (virtual: vftable 0x012A55B4 slot 7, RTTI .?AVCEnginePrimitiveManagerSprites@@).
// wfr3 C16 (u12): the override on engine/CEnginePrimitiveManagerSprites.h (FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSPRITES_CLASS, slot 7 as declared by
//   engine/CEnginePrimitiveManager.h; the landed FlareSprites twin 0x00BCDF10's form), Ego_r / FableWin
//   ?RenderPrimitive@CEnginePrimitiveManagerSprites@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z.
//   The callee is the protected ?RenderSprite@CEnginePrimitiveManagerSprites@@IAEXAAVCEngineInternalPrimitiveSprite@@@Z (0x00BADE40, that row's
//   self; header opt-in _RENDERSPRITE), `this` kept in ecx; Enable +0x08 from engine/CEnginePrimitiveManager.h. Was the made-up free __fastcall
//   CEnginePrimitiveManagerSprites_RenderPrimitive over the extern "C" __stdcall stand-in _SpriteHelper@4.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSPRITES_CLASS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSPRITES_RENDERSPRITE
#include "engine/CArray.h"
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CEnginePrimitiveManagerSprites.h"

ERendered CEnginePrimitiveManagerSprites::RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer layer, CEngineSubPrimitiveChain& chain)
{
    if (!Enable)
        return (ERendered)0;
    RenderSprite((CEngineInternalPrimitiveSprite&)primitive);
    return (ERendered)2;
}
