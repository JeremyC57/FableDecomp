// CTCCarriedActionUseShow::OnActionUse(CThing& user) [Ego_r.pdb; was vfunc_28(CThingAICreature*)] -- a creature shows its carried item to a targeted creature (type 2), applying the item's bonus-item def to the user's hero stats; otherwise report the failed use to the item's interface-0x1A component
// Leaf: ?OnActionUse@CTCCarriedActionUseShow@@UAEXAAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail 0x007ED870, 384 bytes, `ret 4` (vtable slot 10, +0x28; catalogued as vfunc_28).
// Callees: the base use hook 0x007EAB90, CThing::SetAsGameStatePersisted(bool) 0x004C7880, CVectorMap::LowerBound const
// 0x004365B0 (interface 8) and 0x0040F020 (interfaces 4, 0x1A), CTCTargetingBase::IsTargetedThingOfType 0x007F5A70 and
// slots 38 (+0x98) / 33 (+0x84), the show-item action ctor 0x007ED780 (labelled CCreatureAction_GiveItemToThing),
// CThingCreatureBase::SetCurrentAction 0x006644F0, ~CBaseIntelligentPointer 0x00A01C10, ~CCreatureActionBase 0x00693EF0,
// CDefClassBase::GetSubDef<CBonusItemDef> 0x007E1D30, CTCHeroStats::ApplyBonusItemEffects(CBonusItemDef*) 0x0057C4F1,
// the 0x1A component's use hook 0x005D8E50; the def's slot 1 release.
// Layout: the landed CTCCarriedActionUseGive::vfunc_28 0x007ED170 model (copied); CThing def +0x70.
// Shape: the action temporary has an implicit destructor (two pointer dtors and the base); the item def follows the landed
// CTCChest::GetOpenAnimationForCreature holder pattern (the thing's def read before the out pointer is zeroed; the def
// copied out into a register-held holder released at the end) with a same-TU GetSubDef stand-in so the out slot is shared
// with the interface keys; the stats come from the out-parameter GetInterface (component in eax), reusing the user map.
// B_STRONG_21 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x007E1D30, 0x005D8E50, 0x006644F0, 0x007ED780 are called under the home rows' own names.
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
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_SHOWITEMTOTHING_CTOR
#define FABLE_RETAIL_CTCTARGETINGBASE_OFTYPE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBonusItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CCreatureAction_ShowItemToThing.h"
#include "engine/CTCCarriedActionUseShow.h"

void CTCCarriedActionUseShow::OnActionUse(CThing& user)
{
    CTCCarriedActionUseBase::OnActionUse(user);
    ParentThing->SetAsGameStatePersisted(false);
    const CTCTargetingBase* targeting;
    if (user.PeekTC(&targeting) && targeting->IsTargetedThingOfType((ETargetingType)2) && targeting->IsTargetedThingInRange(2)) {
        CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(user);
        creature.SetCurrentAction(CCreatureAction_ShowItemToThing(creature, *targeting->GetPTargetedThing(), GetParentThing()));
        CDefPointer<const CBonusItemDef> def;
        CTCHeroStats* stats;
        if (ParentThing->PeekBaseDef().GetSubDef(&def) && user.GetTC(&stats))
            stats->ApplyBonusItemEffects(*def);
        return;
    }
    CTCInventoryItem* item;
    if (ParentThing->GetTC(&item))
        item->ReturnToInventory();
}
