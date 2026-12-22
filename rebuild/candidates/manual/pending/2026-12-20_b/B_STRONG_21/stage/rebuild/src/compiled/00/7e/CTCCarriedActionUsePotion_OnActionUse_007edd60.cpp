// CTCCarriedActionUsePotion::OnActionUse(CThing& user) [Ego_r.pdb; was vfunc_28(CThing*)] -- drink the carried potion: run the base use hook, apply the potion's bonus-item def to the user's hero stats (when it has them), then kill the potion thing
// Leaf: ?OnActionUse@CTCCarriedActionUsePotion@@UAEXAAVCThing@@@Z
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// (catalogued slot +0x28; it is OnActionUse: the qualified base call is CTCActionUseBase::OnActionUse 0x007EAB90,
// as in the landed CTCCarriedActionUseAbility::OnActionUse 0x007F4D50)
//
// Retail 0x007EDD60, 133 bytes (`ret 4`). Vtable 0x0123FDE4 (CTCCarriedActionUsePotion) slot 28.
// Callees: the base hook @ 0x007EAB90 (empty `ret 4` in another TU), CDefClassBase::GetSubDef
// <CBonusItemDef>(CDefPointer<const CBonusItemDef>*) @ 0x007E1D30 (landed), CVectorMap<ETCInterfaceType,
// CTCBase*>::LowerBound @ 0x0040F020, CTCHeroStats::ApplyBonusItemEffects(const CBonusItemDef*)
// @ 0x0057C4F1, CThing::Kill(bool) @ 0x004C9B80, the def's virtual slot 1 (release at zero).
// Layout: CThing PDef_Object +0x70 (the parent thing's def), the interface bitset +0x20 and map +0x44.
// Shape: GetSubDef has a same-TU out-slot-only stand-in body, so the CDefPointer local (starting null) is homed in the
// dead `user` argument slot (user rides in esi) and that slot is reused for the interface key; the def class is read into
// a local first (`mov eax,[edi+4] ; mov ecx,[eax+70h]`); the hero stats come from the out-parameter GetInterface
// (bitset test, LowerBound, end/hit choice, `*out = component`: the component goes through eax into ecx); the pointer's
// release has a null test and no null store (the object is in ebx).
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
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CDEFPOINTER_CBONUSITEMDEF_SETDYNAMICCAST_SIZE_BODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBonusItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCCarriedActionUsePotion.h"

void CTCCarriedActionUsePotion::OnActionUse(CThing& user)
{
    CTCCarriedActionUseBase::OnActionUse(user);
    CDefPointer<const CBonusItemDef> def;
    if (ParentThing->PeekBaseDef().GetSubDef(&def)) {
        CTCHeroStats* stats;
        if (user.GetTC(&stats))
            stats->ApplyBonusItemEffects(*def);
    }
    ParentThing->Kill(true);
}
