// CTCCarriedActionUseFish::OnActionUse(CThing& user) -- base OnActionUse; aimed at a wall mount, a live creature user gets the action of mounting the fish; otherwise the fish's bonus-item def is applied to the user's hero stats and the fish is killed
// Leaf: ?OnActionUse@CTCCarriedActionUseFish@@UAEXAAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EDBE0, length 235 bytes (+ int3 padding). Vtable slot 28 ("vfunc_28"), `ret 4`.
// Callees: CTCActionUseBase::OnActionUse @ 0x007EAB90 (qualified; manifest "$E2"), CTCCarriedActionUseFish::IsWallMountTargeted
// (const CThing&) const @ 0x007EDB80, CCreatureAction_UseWallMount::CCreatureAction_UseWallMount @ 0x00843610 (vtable 0x0127498C
// per RTTI; the manifest's "CCreatureAction_DeclarePlayerACriminal" is propagated), CThingCreatureBase::SetCurrentAction @ 0x006644F0,
// ~CBaseIntelligentPointer @ 0x00A01C10, ~CCreatureActionBase @ 0x00693EF0, CDefClassBase::GetSubDef<CBonusItemDef> @ 0x007E1D30
// (on the fish's def, +0x70), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (inlined GetInterface for CTCHeroStats,
// type 4 = bit 4 of CThing+0x20), CTCHeroStats::ApplyBonusItemEffects(const CBonusItemDef&) @ 0x0057C4F1, CThing::Kill(bool)
// @ 0x004C9B80, the def's virtual Destroy (slot 1).
// Shape: the wall-mount arm returns on its own; the 0xB0-byte action temporary (CCreatureActionBase 0xA8 + an intelligent
// pointer) is passed by reference straight from the ctor and destroyed inline (novtable leaf); the bonus def is read from its out
// pointer right after GetSubDef (ebx) and released by hand at the end.
// B_STRONG_21 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x007E1D30 is called under the home row's own name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CBONUSITEMDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CBONUSITEMDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_APPLYBONUSITEMEFFECTS
#define FABLE_RETAIL_CDEFPOINTER_CBONUSITEMDEF_SETDYNAMICCAST_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_CLASS
#define FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_IMPLICIT_DTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBonusItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCHeroStats.h"
#include "engine/CCreatureAction_UseWallMount.h"
#include "engine/CTCCarriedActionUseFish.h"

void CTCCarriedActionUseFish::OnActionUse(CThing& user)
{
    CTCCarriedActionUseBase::OnActionUse(user);
    if (IsWallMountTargeted(user)) {
        CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(&user);
        if (creature && !creature->IsDead())
            creature->SetCurrentAction(CCreatureAction_UseWallMount(*creature, GetParentThing()));
    } else {
        CDefPointer<const CBonusItemDef> def;
        CTCHeroStats* stats;
        if (ParentThing->PeekBaseDef().GetSubDef(&def) && user.GetTC(&stats))
            stats->ApplyBonusItemEffects(*def);
        ParentThing->Kill(true);
    }
}
