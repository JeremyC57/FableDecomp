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
//   MC1_NCSEQ_2 adds the two line-of-sight predicates NCombatSequenceIsValidModules::IsToFireRangedWeaponAtTarget 0x009056F0 and
//   IsTargetInLineOfSight 0x00905A20 (thin rows 009056f0 / 00905a20). Their source order follows FableWin.pdb's debug copies (0x02B3C600 /
//   0x02B3D490, combat_sequence_isvalid_predicates.obj): the direction, the centre `(creature + target) / 2.0f`, the radius
//   `GetMagnitude2D() / 2.0f`, the two eye/fire points, the IsNot(creature) / IsNot(target) / IsInFOV filters bound by GFFilter_Bind3 into
//   GetAllThingsInRoughArea (the landed 0x00905D10 instantiation), the camera manager's CTools::IsLineOfSight. The opt-ins after
//   FABLE_RETAIL_C3DVECTOR are theirs; the three older rows grade unchanged with them.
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
#define FABLE_RETAIL_CTCWEAPON_AIMING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ORIGINAL_SUM_PASS23
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_LOOKAROUND
#define FABLE_RETAIL_CAMERA_FRAME_UPDATE_PASS29
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_CTHINGFILTER_ISINFOV_CTOR
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYPROJECTILEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CREATE_SHOT_PASS32
#include "fable_string.h"
#include <stddef.h>
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/C2DVector.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingFilter_IsInFOV.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/CCombatAbilityUseProjectileWeaponDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CRightHandedSet.h"
#include "engine/NThingShotHelpers.h"
namespace NCreatureAI {
bool __fastcall IsThingRunningAwayFromCombat(const CThing& thing);
}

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
namespace NCombatSequenceIsValidModules {
bool __fastcall IsToFireRangedWeaponAtTarget(const CThingCreatureBase& creature, const CThingCreatureBase& target);
bool __fastcall IsTargetInLineOfSight(const CThingCreatureBase& creature, const CThingCreatureBase& target);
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

// 0x009056F0: the creature's projectile-weapon sub-def, a loaded live ranged weapon aimed for the sub-def's duration (or a target running
// away), and nothing between the creature's fire position and the target's fire-at point within a 25-degree cone.
bool __fastcall NCombatSequenceIsValidModules::IsToFireRangedWeaponAtTarget(const CThingCreatureBase& creature, const CThingCreatureBase& target)
{
    CDefPointer<const CCombatAbilityUseProjectileWeaponDef> projectile_def;
    if (!creature.GetCombatTypeDef().GetSubDef(&projectile_def))
        return false;
    CThing* weapon_thing = GetPRangedWeaponFromCreature(creature);
    if (IS_THING_ALIVE(weapon_thing)) {
        const CTCWeapon* weapon;
        weapon_thing->PeekTC(TCI_WEAPON, &weapon);
        if (weapon->IsProjectileWeaponLoaded()) {
            if (weapon->IsAimedForLongEnough(projectile_def->CombatAbility.SecondsDuration) || NCreatureAI::IsThingRunningAwayFromCombat(target)) {
                C3DVector direction = target.GetPos() - creature.GetPos();
                const C3DVector& target_pos = target.GetPos();
                const C3DVector& creature_pos = creature.GetPos();
                C3DVector centre = (creature_pos + target_pos) / 2.0f;
                float radius = direction.GetMagnitude2D() / 2.0f;
                C3DVector fire_pos;
                CRightHandedSet fire_orientation;
                NThingShot::GetCreatureFirePosAndOrientation(creature, fire_pos, fire_orientation);
                C3DVector fire_at_pos = NThingShot::GetCreatureFireAtPos(target);
                const CWorld& world = creature.PeekComponent().PeekWorld();
                const CThingSearchTools& search_tools = world.PeekThingSearchTools();
                CThingFilter_IsNot not_me(creature);
                CThingFilter_IsNot not_target(target);
                CThingFilter_IsInFOV fov_filter(fire_pos, direction, 25.0f / 360.0f, 0.0f, false);
                std::vector<const CThing*> things;
                search_tools.GetAllThingsInRoughArea<const CThing>(C2DBoxI(centre.ToC2DCoordI(), (long)radius),
                    GFFilter_Bind3(not_me, not_target, fov_filter), things);
                const CGameCameraManager* pcam_man;
                world.PeekGameCamera()->GetCameraManager(&pcam_man);
                C3DVector hit_pos;
                C3DVector hit_normal;
                float hit_distance;
                const CThing* hit_thing;
                if (pcam_man->GetCameraTools().IsLineOfSight(things, fire_pos, fire_at_pos, hit_pos, hit_normal, hit_distance, &hit_thing,
                        (NCameraModes::CTools::ELOSTest)(NCameraModes::CTools::TEST_ALL | NCameraModes::CTools::TEST_PASSABILITY), false))
                    return true;
                return false;
            }
        }
    }
    return false;
}

// 0x00905A20: nothing between the two creatures' eye points (2 above their positions) within the creature's combat FOV blocks the line.
bool __fastcall NCombatSequenceIsValidModules::IsTargetInLineOfSight(const CThingCreatureBase& creature, const CThingCreatureBase& target)
{
    C3DVector direction = target.GetPos() - creature.GetPos();
    C3DVector centre = (creature.GetPos() + target.GetPos()) / 2.0f;
    float radius = direction.GetMagnitude2D() / 2.0f;
    C3DVector from = creature.GetPos() + C3DVector(0.0f, 0.0f, 2.0f);
    C3DVector to = target.GetPos() + C3DVector(0.0f, 0.0f, 2.0f);
    const CWorld& world = creature.PeekComponent().PeekWorld();
    const CThingSearchTools& search_tools = world.PeekThingSearchTools();
    CThingFilter_IsNot not_me(creature);
    CThingFilter_IsNot not_target(target);
    CThingFilter_IsInFOV fov_filter(from, direction, creature.GetCombatTypeDef().CombatFOV / 360.0f, 0.0f, false);
    std::vector<const CThing*> things;
    search_tools.GetAllThingsInRoughArea<const CThing>(C2DBoxI(centre.ToC2DCoordI(), (long)radius),
        GFFilter_Bind3(not_me, not_target, fov_filter), things);
    const CGameCameraManager* pcam_man;
    world.PeekGameCamera()->GetCameraManager(&pcam_man);
    C3DVector hit_pos;
    C3DVector hit_normal;
    float hit_distance;
    const CThing* hit_thing;
    if (pcam_man->GetCameraTools().IsLineOfSight(things, from, to, hit_pos, hit_normal, hit_distance, &hit_thing, NCameraModes::CTools::TEST_ALL, false))
        return true;
    return false;
}
