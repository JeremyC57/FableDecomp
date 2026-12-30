// CThingCreatureBase::GetAnimationSpeedMultiplier() const -- the speed of the creature's animations: speed of turning on the spot, haste (twice) for actions, and for strikes the hero's strike speed scaled by the weapon and held between the two limits; divided by the square of the bullet time slowdown, then the square root
// Leaf: ?GetAnimationSpeedMultiplier@CThingCreatureBase@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006655A0, 700 bytes.
// Name: Ego_r.pdb and FableWin.pdb. The statements and the names of the members are those of the debug build (FableWin 0x01D9EA70). The constants 1.0 of the weapon part are floats in Fable.exe (0x0122DED8) and doubles in the debug build.
// Every class but the ones named here comes from the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_INTERRUPTION
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_CTCHASTE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_PASS28
#define FABLE_RETAIL_CTCHASTE_HP28_GETACTIONSPEEDMULTIPLIER_CONST
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STRIKESPEED
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_GETANIMATIONSPEEDVALUE_DECL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_BULLETTIME_CONST
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#define FABLE_RETAIL_CBULLETTIMEMANAGER_SLOWDOWNMULTIPLIER
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_STLP_SET_EMPTY
#include <math.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/ThingAlive.h"
#include "engine/CTCLook.h"
#include "engine/CTCHaste.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CWorld.h"
#include "engine/CBulletTimeManager.h"

float CThingCreatureBase::GetAnimationSpeedMultiplier() const
{
    float speed = 1.0f;
    bool affected_by_haste = false;
    bool affected_by_hero_stats = false;
    if (!PCurrentAction.IsNull() && !PCurrentAction->IsFinished()) {
        if (PCurrentAction->IsStrikeAction() || (PCurrentAction->GetInterruptionGroupID() == 100 && PCurrentAction->GetInterruptionPriority() >= 100)) {
            affected_by_haste = true;
            affected_by_hero_stats = true;
        }
        if (PCurrentAction->IsAffectedByHaste())
            affected_by_haste = true;
        if (PCurrentAction->IsAffectedByHeroStats())
            affected_by_hero_stats = true;
    }
    const CTCLook* look;
    if (PeekTC(TCI_LOOK, &look) && look->IsCurrentlyTurningViaAnimation())
        speed *= look->GetAnimationTurningSpeedMultiplier();
    const CTCHaste* haste;
    if (affected_by_haste && PeekTC(TCI_HASTE, &haste)) {
        float haste_multiplier = haste->GetActionSpeedMultiplier();
        speed *= haste_multiplier;
        speed *= haste_multiplier;
    }
    if (affected_by_hero_stats) {
        float strike_speed = 1.0f;
        float limit_low = 0.5f;
        float limit_high = 2.0f;
        const CTCHeroExperience* experience;
        if (PeekTC(TCI_HERO_EXPERIENCE, &experience)) {
            strike_speed *= experience->GetMeleeStrikeAnimationSpeedMultiplier();
            limit_low = experience->GetMeleeStrikeAnimationSpeedMultiplierLimitLow();
            limit_high = experience->GetMeleeStrikeAnimationSpeedMultiplierLimitHigh();
        }
        const CTCCarrying* carrying;
        if (PeekTC(TCI_CARRYING, &carrying)) {
            CThing* weapon = carrying->GetThingInPrimarySlot();
            const CTCWeapon* weapon_tc;
            if (IS_THING_ALIVE(weapon) && weapon->PeekTC(TCI_WEAPON, &weapon_tc)) {
                float value = weapon_tc->GetAnimationSpeedValue();
                if (value < 1.0f)
                    strike_speed *= (1.0f - limit_low) * (value + 1.0f) + limit_low;
                else
                    strike_speed *= (limit_high - 1.0f) * value + 1.0f;
            }
        }
        if (strike_speed < limit_low)
            strike_speed = limit_low;
        else if (strike_speed > limit_high)
            strike_speed = limit_high;
        speed *= strike_speed;
    }
    if (PeekWorld().GetBulletTimeManager().IsBulletTimeActive() && IsAffectedByBulletTime()) {
        float slowdown = PeekWorld().GetBulletTimeManager().GetBulletTimeSlowdownMultiplier();
        speed /= slowdown * slowdown;
    }
    return GFRoot(speed);
}
