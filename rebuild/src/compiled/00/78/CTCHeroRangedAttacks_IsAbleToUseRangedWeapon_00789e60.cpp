// CTCHeroRangedAttacks::IsAbleToUseRangedWeapon -- whether the hero may fire: no locked ability, no spell mode, no long action of group 100, a live projectile weapon in hand, and the strafe or roll mode
// Leaf: ?IsAbleToUseRangedWeapon@CTCHeroRangedAttacks@@ABE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00789E60, 363 bytes, __thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CThing::PeekPlayer 0x004C7A10, CTCCarrying::GetThingInPrimarySlot 0x006A1440, CTCWeapon::IsProjectileWeapon 0x005DAA40,
//   CTCCreatureModeManager::GetCurrentMode 0x0073A6E0, CModeBase::GetType (virtual slot 1).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_PEEKPLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_INTERRUPTION
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISSPELLMODE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTCSPECIALABILITIES
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CPlayer.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NCreatureMode.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/ThingAlive.h"

bool CTCHeroRangedAttacks::IsAbleToUseRangedWeapon() const
{
    const CTCSpecialAbilities* ptc_abilities;
    if (GetParentThing().PeekTC(&ptc_abilities) && ptc_abilities->GetAbilityMutexLock())
        return false;
    if (GetParentThing().PeekPlayer().IsSpellMode())
        return false;
    const CCreatureActionBase* paction = PParentCreature->PeekPCurrentAction();
    if (paction && paction->GetInterruptionGroupID() == 100 && paction->GetInterruptionPriority() >= 250)
        return false;

    const CTCCarrying* ptc_carrying;
    GetParentThing().PeekTC(TCI_CARRYING, &ptc_carrying);
    const CThing* pweapon = ptc_carrying->GetThingInPrimarySlot();
    const CTCWeapon* ptc_weapon;
    if (!IS_THING_ALIVE(pweapon) || !pweapon->PeekTC(TCI_WEAPON, &ptc_weapon) || !ptc_weapon->IsProjectileWeapon())
        return false;

    const CTCCreatureModeManager* ptc_mode_manager;
    GetParentThing().PeekTC(&ptc_mode_manager);
    unsigned long mode = ptc_mode_manager->GetCurrentMode().GetType();
    if (mode == NCreatureMode::MODE_STRAFE || mode == NCreatureMode::MODE_ROLL)
        return true;
    return false;
}
