// CEngineLightingManager::RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer, CEngineSubPrimitiveChain&) -- a point light (type 15) or a spot light (type 16) is added to the lighting manager and reported as handled (2); anything else is ignored (0)
// Leaf: ?RenderPrimitive@CEngineLightingManager@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B481E0, 50 bytes, `ret 0Ch` three times; vftable slot 7.
// Callees: AddLightPrimitive @ 0x00B47FD0 (point) and @ 0x00B480E0 (spot), both members on `this` (ecx passes straight through).
// NF563 (2026-12-01, NF554-1 slot-named row, slot 7 of vftable 0x012A2274, RTTI .?AVCEngineLightingManager@@): onto engine/CEngineLightingManager.h
//   (the slot 7 declaration, virtual) in the landed 0x00B47FD0 include recipe, the type through engine/CEngineInternalPrimitiveBase.h
//   (CEnginePersistentPrimitiveBase::GetType, Type +8; FableWin's body calls it); Ego_r.pdb 0x009BD6E0 / FableWin.pdb
//   ?RenderPrimitive@CEngineLightingManager@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z.
//   Second check (NF542-2): Ego_r's 50-byte twin calls the point overload then the spot overload at the same points (`ret 0Ch` three times).
//   The spot overload needs the header-lane opt-in FABLE_RETAIL_CENGINELIGHTINGMANAGER_ADDSPOTLIGHTPRIMITIVE (the header declares only the
//   point overload). Was the row-local stand-in ?RenderPrimitive@CEngineLightingManager@@QAEJPAVCEngineInternalPrimitiveBase@@JJ@Z.
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SHADOWED_UPDATE_PASS23
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_ADDLIGHTPRIMITIVE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_ADDSPOTLIGHTPRIMITIVE
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_STLP_TAG_CTORS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#include "engine/CEngineLightingManager.h"
#include "engine/CEngineInternalPrimitiveBase.h"
class CEngineInternalPrimitiveLight;
class CEngineInternalPrimitiveShadowedSpotLight;

ERendered CEngineLightingManager::RenderPrimitive(CEngineInternalPrimitiveBase& primitive, EEngineRenderLayer, CEngineSubPrimitiveChain&)
{
    if (primitive.GetType() == 15) {
        AddLightPrimitive((const CEngineInternalPrimitiveLight&)primitive);
        return (ERendered)2;
    }
    if (primitive.GetType() == 16) {
        AddLightPrimitive((const CEngineInternalPrimitiveShadowedSpotLight&)primitive);
        return (ERendered)2;
    }
    return (ERendered)0;
}
