// CTCCarriedActionUseAbility::OnActionUse(CThing& user) -- base OnActionUse; a user with an ability inventory is told the carried item's ability was used; then the item's showable component is notified
// Leaf: ?OnActionUse@CTCCarriedActionUseAbility@@UAEXAAVCThing@@@Z
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F4D50, length 186 bytes (+ int3 padding). Vtable slot 28 ("vfunc_28" in the
// catalog), `ret 4`.
// Callees: CTCActionUseBase::OnActionUse @ 0x007EAB90 (qualified; manifest "$E2"), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
// @ 0x0040F020 (inlined lookups: the user's CTCInventoryAbilities, type 0x6F = bit 15 of CThing+0x2C; the item's showable
// component, type 0x1A = bit 26 of +0x20), CDefClassBase::GetSubDef<CAbilityDef> @ 0x005936C2 (on the item's def, +0x70),
// CTCInventoryAbilities::OnSpecialAbilityUsed(long, bool) @ 0x005EEA9B, the showable component's OnShowEnded @ 0x005D8E50 (landed
// name, unproven), the def's virtual Destroy (slot 1). The ability index is CAbilityDef +0x28.
// Shape: HasTC + one-ternary GetTC: the abilities component is a named local (esi) and the showable component lands in ecx;
// the def is read from its out pointer right after GetSubDef into edi and released by hand inside the block.
// B_STRONG_21 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x005936C2 is called under the home row's own name.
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
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CABILITYDEF_SUBDEF
#define FABLE_RETAIL_CABILITYDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ONSPECIALABILITYBUTTONPRESSED
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CABILITYDEF_SIZE_BODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/_quarantine/CAbilityDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCCarriedActionUseAbility.h"

void CTCCarriedActionUseAbility::OnActionUse(CThing& user)
{
    CTCCarriedActionUseBase::OnActionUse(user);
    CTCInventoryAbilities* abilities;
    if (user.GetTC(&abilities)) {
        CDefPointer<const CAbilityDef> def;
        if (ParentThing->PeekBaseDef().GetSubDef(&def))
            abilities->OnSpecialAbilityUsed((EHeroAbility)def->Ability, true);
    }
    CTCInventoryItem* item;
    if (ParentThing->GetTC(&item))
        item->ReturnToInventory();
}
