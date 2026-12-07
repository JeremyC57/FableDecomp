// CTCInventoryAbilities::Copy(const CTCBase&) -- copies another abilities inventory (base state unless suppressed, then the spent experience, abilities, buttons and the initialised flag)
// Leaf: ?Copy@CTCInventoryAbilities@@UAEXABVCTCBase@@@Z
// Port (agent DEF47, 2026-12-07, R46-2): onto engine/CTCInventoryAbilities.h (the landed ctor 0x005F3BCF's set, CTOR_VSLOTS declares this
//   slot-12 override) with the base / screen Copy declarations of the landed CTCInventoryStats::Copy 0x005CDC1C. Was the row-local model
//   with the made-up binders ?Copy@CTCInventoryBase@@UAEXPBU1@@Z (the last stale line at 0x005BFB96), ?Copy@CInventoryScreenBase@@UAEXPBU1@@Z,
//   ??4CAbilityEntryVector@@ and ??4CAbilityButtonMap@@; each call now binds its callee's PDB self.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F3DC6, 118 bytes (+2 int3); size TU, `ret 4`. Vtable 0x01256AD4 slot 12.
// Name: Ego_r.pdb + FableWin.pdb ?Copy@CTCInventoryAbilities@@UAEXABVCTCBase@@@Z.
// Callees: NInventory::CTCInventoryBase::Copy 0x005BFB96 and NHeroInformationScreens::CBase::Copy 0x0066E7A6 (an empty `ret 4`), both
//   skipped while NThingManager::HeroSwapInProgress (0x013B8A88) is set; vector<long>::operator= 0x00454886,
//   vector<pair<long, CDefPointer<const CHeroAbilityDef> > >::operator= 0x005FA1BA, CVectorMap<long, EHeroAbility>::operator= 0x005F9BB2
//   (the implicit one, out of line in this size TU).
// Shape: the screen base is reached through a pointer conversion inside the branch (retail's null-checked `neg ; sbb ; and`); the member
//   copies are plain assignments in declaration order, the bool last.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_MENUDISPLAYLISTS
#define FABLE_RETAIL_CTCINVENTORYBASE_SERIALISED_PASS27
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#define FABLE_RETAIL_CTCINVENTORYABILITIES_CTOR_VSLOTS
#include "rebuild_abi.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryAbilities.h"
namespace NThingManager { extern bool HeroSwapInProgress; }   // 0x013B8A88 (Ego_d.pdb ?HeroSwapInProgress@NThingManager@@3_NA)

void CTCInventoryAbilities::Copy(const CTCBase& other)
{
    const CTCInventoryAbilities* source = static_cast<const CTCInventoryAbilities*>(&other);
    if (!NThingManager::HeroSwapInProgress) {
        NInventory::CTCInventoryBase::Copy(other);
        const NHeroInformationScreens::CBase* screen = source;
        NHeroInformationScreens::CBase::Copy(*screen);
    }
    ExperienceSpentOnAbilities = source->ExperienceSpentOnAbilities;
    Abilities = source->Abilities;
    AbilityButtons = source->AbilityButtons;
    Initialised = source->Initialised;
}
