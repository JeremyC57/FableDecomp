// CWorld::EAUseProjectileWeaponThirdPerson(const CGameEvent*) -- the third-person projectile-weapon event: unless the player is
// viewing the hero or already in the mode, put a living, unblocked hero whose primary-slot item is a projectile weapon into the
// third-person projectile mode (the PC aiming variant when the console flag is set), unless the best enemy to attack is z-targetable
// Leaf: ?EAUseProjectileWeaponThirdPerson@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062D190, 492 bytes, thiscall, `ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ?EAUseProjectileWeaponThirdPerson@CWorld@@QAEXPBVCGameEvent@@@Z; engine/CWorld.h declares it at
//   0x0062D190 (the event-dispatch table of the CWorld TU).
// Callees: CWorld::GetPlayer 0x0049D850, CPlayer::HasMode 0x00634160 / GetCurrentMode 0x00633BE0 / GetPControlledCreature 0x00487DC0 /
//   AddMode 0x006345C0, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const 0x004365B0 (the inline PeekTC), CThingCreatureBase::
//   IsBlocking 0x00664D00 / IsFreeToPerformAction 0x00662210, CTCCarrying::GetThingInPrimarySlot 0x006A1440, the CWorld TU's
//   anonymous-namespace CCreatureAction_HeroRangedWeaponUseDummy ctor 0x0062E9B0 (landed; precedent for a cross-row anonymous-namespace
//   callee: 0x00807520 -> 0x00806990), ~CCombatActionBase 0x0062E900, IS_THING_ALIVE<CThing*> 0x0040DCE0 / <CThingCreatureBase*>
//   0x005C05C0 (out of line), CTCWeapon::IsProjectileWeapon 0x005DAA40, CTCTargetingBase slot 29 GetPBestEnemyCreatureForAttack (twice).
// Global: NGlobalConsole::GUsePCProjectileWeaponThirdPersonAimingMode 0x01375751 (bool; one PDB: Ego_d carved
//   ?GUsePCProjectileWeaponThirdPersonAimingMode@NGlobalConsole@@3_NA; read only here; the mode it picks, 46 v 34, is
//   PLAYER_MODE_PC_PROJECTILE_WEAPON_THIRD_PERSON_AIMING v PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON).
// Form: the landed CWorld EA siblings 0x0062BB70 (hero / carrying / weapon checks) and 0x0062AE50 (targeting, z-targetable test).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_TARGET_INFO_PASS30
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_NGLOBALCONSOLE_USEPCPROJECTILEWEAPONTHIRDPERSONAIMINGMODE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCTargeted.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/NGlobalConsole.h"

namespace {
class CCreatureAction_HeroRangedWeaponUseDummy : public CCombatActionBase {   // the CWorld TU's own action (row 0x0062E9B0)
public:
    CCreatureAction_HeroRangedWeaponUseDummy(CThingCreatureBase& creature);   // 0x0062E9B0
};
}

void CWorld::EAUseProjectileWeaponThirdPerson(const CGameEvent* event)
{
    CPlayer& view_player = *GetPlayer(event->GetPlayerNumber());
    if (view_player.HasMode(PLAYER_MODE_VIEW_HERO))
        return;
    CPlayer* player = GetPlayer(event->GetPlayerNumber());
    if (!player || player->GetCurrentMode() == PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON)
        return;
    CThingPlayerCreature* hero = player->GetPControlledCreature();
    if (!hero || hero->IsDead())
        return;
    const CTCCarrying* carrying;
    if (!hero->PeekTC(TCI_CARRYING, &carrying) || hero->IsBlocking())
        return;
    CThing* item = carrying->GetThingInPrimarySlot();
    bool free_to_use = hero->IsFreeToPerformAction(CCreatureAction_HeroRangedWeaponUseDummy(*hero));
    const CTCWeapon* weapon;
    if (free_to_use && IS_THING_ALIVE(item) &&
        item->PeekTC(TCI_WEAPON, &weapon) && weapon->IsProjectileWeapon()) {
        const CTCTargetingBase* targeting;
        hero->PeekTC(TCI_TARGETING, &targeting);
        CThingCreatureBase* enemy = targeting->GetPBestEnemyCreatureForAttack();
        const CTCTargeted* targeted;
        if (IS_THING_ALIVE(enemy) && targeting->GetPBestEnemyCreatureForAttack()->PeekTC(TCI_TARGETED, &targeted) && targeted->IsZTargetable())
            return;
        player->AddMode(NGlobalConsole::GUsePCProjectileWeaponThirdPersonAimingMode ? PLAYER_MODE_PC_PROJECTILE_WEAPON_THIRD_PERSON_AIMING
            : PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON, false);
    }
}
