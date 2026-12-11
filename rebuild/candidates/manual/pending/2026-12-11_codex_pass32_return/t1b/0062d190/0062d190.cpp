// Leaf: ?EAUseProjectileWeaponThirdPerson@CWorld@@QAEXPBVCGameEvent@@@Z
// Flags: /O2 /Oy /W3
// Inferred: Ego_d 1563..1611 gives the blocks, FableWin +0x477..+0x492 assigns both mode alternatives.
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
#include "engine/ETargetingType.h"
#include "engine/CTCTargeted.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/NGlobalConsole.h"

#define FABLE_RETAIL_CWORLD_HERO_RANGED_DUMMY
#include "engine/CCreatureAction_HeroRangedWeaponUseDummy.h"

void CWorld::EAUseProjectileWeaponThirdPerson(const CGameEvent* event)
{
    {
        CPlayer& player = *GetPlayer(event->GetPlayerNumber());
        if (player.HasMode(PLAYER_MODE_VIEW_HERO))
            return;
    }
    CPlayer* pplayer = GetPlayer(event->GetPlayerNumber());
    if (pplayer && pplayer->GetCurrentMode() != PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON) {
        CThingPlayerCreature* phero = pplayer->GetPControlledCreature();
        const CTCCarrying* ptc_carrying;
        if (phero && !phero->IsDead() && phero->PeekTC(TCI_CARRYING, &ptc_carrying) && !phero->IsBlocking()) {
            CThing* pcarried = ptc_carrying->GetThingInPrimarySlot();
            if (phero->IsFreeToPerformAction(CCreatureAction_HeroRangedWeaponUseDummy(*phero))) {
                const CTCWeapon* ptc_weapon;
                if (IS_THING_ALIVE(pcarried) && pcarried->PeekTC(TCI_WEAPON, &ptc_weapon) && ptc_weapon->IsProjectileWeapon()) {
                    const CTCTargetingBase* ptc_targ;
                    phero->PeekTC(TCI_TARGETING, &ptc_targ);
                    bool block_mode = false;
                    if (IS_THING_ALIVE(ptc_targ->GetPBestEnemyCreatureForAttack())) {
                        const CTCTargeted* ptc_targeted;
                        if (ptc_targ->GetPBestEnemyCreatureForAttack()->PeekTC(TCI_TARGETED, &ptc_targeted) && (ptc_targeted->GetTargetingFlags() & TARGETING_STAB))
                            block_mode = true;
                    }
                    if (!block_mode) {
                        EPlayerMode pl_mode;
                        if (NGlobalConsole::GUsePCProjectileWeaponThirdPersonAimingMode)
                            pl_mode = PLAYER_MODE_PC_PROJECTILE_WEAPON_THIRD_PERSON_AIMING;
                        else
                            pl_mode = PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON;
                        pplayer->AddMode(pl_mode, false);
                    }
                }
            }
        }
    }
}
