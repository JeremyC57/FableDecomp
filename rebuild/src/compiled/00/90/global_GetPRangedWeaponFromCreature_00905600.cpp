// GetPRangedWeaponFromCreature(const CThingCreatureBase& creature) -- the live projectile weapon in the creature's primary carry slot, or null
// Leaf: ?GetPRangedWeaponFromCreature@?A0x3295c2ae@@YIPAVCThing@@ABVCThingCreatureBase@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +4.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00905600, 138 bytes, __fastcall (creature in ecx), returns CThing*.
// Identity: Ego_r.pdb `?GetPRangedWeaponFromCreature@?A0x3295c2ae@@YIPAVCThing@@ABVCThingCreatureBase@@@Z` -- a file-local (anonymous
//   namespace) helper of the combat-sequence modules TU (Ego_r order: .. IsToLoadRangedWeapon, IsAbleToSummon, IsToFireRangedWeaponAtTarget,
//   IsTargetInLineOfSight, OnStartContinueAiming); its retail callers are in the same TU.
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound(const ETCInterfaceType&) const 0x004365B0,
//   CTCCarrying::GetThingInPrimarySlot() const 0x006A1440, CTCWeapon::IsProjectileWeapon() const 0x005DAA40.
// Layout (retail, as the landed CTCCarrying::IsThingCarryingRangedWeapon 0x006A1620): the component-presence bitset at
//   +0x20 (carrying 0x46 = byte +0x28 bit 6, weapon 0x48 = dword +0x28 bit 8), the sorted {kind, component} vector
//   map at +0x44, the Dead bit = bit 0 of +0x91.
// Shape: the twin of 0x006A1620 returning the item instead of the weapon's bool: PeekTC<T> (HasTC + Find with a
//   converted key temporary sharing the one `push ecx` frame word), IsThingAlive, and the three-way && whose
//   success returns the item kept in edi; every miss shares the `xor eax,eax` tail.
// TU (MC1_NCSEQ_1, Option S): this file is the whole retail translation unit around the helper. It also defines the helper's retail callers
//   NCombatSequenceIsValidModules::IsToLoadRangedWeapon 0x00905690 and NCombatSequenceOnStartModules::OnStartContinueAiming 0x00905C30,
//   graded by their own thin rows that include this file; they replace the old stand-in caller `CallGetPRangedWeaponFromCreature`.
//   Shared headers: engine/CThingCreatureBase.h, engine/CTCCarrying.h, engine/CTCWeapon.h (IsThingAlive is CThing.h's IS_THING_ALIVE).
//   The component queries use the id form PeekTC / GetTC(TCI_x, &tc) (same expansion): the one-argument form leaves unreferenced pick-any
//   copies ??$PeekTC@$$CBVCTCCarrying@@ / $$CBVCTCWeapon@@ / ??$GetTC@VCTCWeapon@@ that differ from retail's out-of-line copies
//   (0x0059422B / 0x005C155B / 0x005C1688); the id-form instantiations have no retail copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_LOADING
#define FABLE_RETAIL_CTCWEAPON_SETAIMING
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"

namespace {
CThing* __fastcall GetPRangedWeaponFromCreature(const CThingCreatureBase& creature)
{
    const CTCCarrying* carrying;
    if (creature.PeekTC(TCI_CARRYING, &carrying)) {
        CThing* item = carrying->GetThingInPrimarySlot();
        const CTCWeapon* weapon;
        if (IS_THING_ALIVE(item) && item->PeekTC(TCI_WEAPON, &weapon) && weapon->IsProjectileWeapon())
            return item;
    }
    return 0;
}
}

namespace NCombatSequenceIsValidModules {
bool __fastcall IsToLoadRangedWeapon(const CThingCreatureBase& creature, const CThingCreatureBase& target);
}
namespace NCombatSequenceOnStartModules {
void __fastcall OnStartContinueAiming(CThingCreatureBase& creature, CThingCreatureBase& target);
}

// 0x00905690: a live ranged weapon that is not loaded yet. The weapon component is read unchecked (the helper has proven it present).
bool __fastcall NCombatSequenceIsValidModules::IsToLoadRangedWeapon(const CThingCreatureBase& creature, const CThingCreatureBase&)
{
    CThing* weapon_thing = GetPRangedWeaponFromCreature(creature);
    if (IS_THING_ALIVE(weapon_thing)) {
        const CTCWeapon* weapon;
        weapon_thing->PeekTC(TCI_WEAPON, &weapon);
        if (!weapon->IsProjectileWeaponLoaded())
            return true;
    }
    return false;
}

// 0x00905C30: start aiming the ranged weapon (the non-const GetTC: CVectorMap::LowerBound 0x0040F020).
void __fastcall NCombatSequenceOnStartModules::OnStartContinueAiming(CThingCreatureBase& creature, CThingCreatureBase&)
{
    CThing* weapon_thing = GetPRangedWeaponFromCreature(creature);
    if (weapon_thing) {
        CTCWeapon* weapon;
        weapon_thing->GetTC(TCI_WEAPON, &weapon);
        weapon->SetAiming();
    }
}
