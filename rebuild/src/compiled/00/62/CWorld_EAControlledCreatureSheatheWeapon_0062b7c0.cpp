// CWorld::EAControlledCreatureSheatheWeapon(const CGameEvent* event) -- the player's creature puts its weapon back into the inventory and stops aiming
// Leaf: ?EAControlledCreatureSheatheWeapon@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062B7C0, 280 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CWorld::GetPlayer 0x0049D850, CTCCarrying::GetThingInPrimarySlot 0x006A1440, CCreatureAction_SheatheItemToInventory's constructor 0x0069FFD0,
//   CThingCreatureBase::SetCurrentAction 0x006644F0, CTCHeroRangedAttacks::CancelAimingWeapon 0x00789FF0 and ResetProjectileWeaponMode 0x00789B30, CPlayer::RemoveMode 0x00634190.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SheatheItemToInventory.h"

void CWorld::EAControlledCreatureSheatheWeapon(const CGameEvent* event)
{
    CPlayer* pplayer = GetPlayer(event->GetPlayerNumber());
    if (pplayer->HasMode(PLAYER_MODE_VIEW_HERO))
        return;
    pplayer = GetPlayer(event->GetPlayerNumber());
    CThingPlayerCreature* pcreature = pplayer->GetPControlledCreature();
    CTCCarrying* ptc_carrying;
    if (pcreature && !pcreature->IsDead() && pcreature->GetTC(&ptc_carrying)) {
        CThing* pthing = ptc_carrying->GetThingInPrimarySlot();
        if (pthing && !pthing->IsDead() && pthing->HasTC(TCI_WEAPON))
            pcreature->SetCurrentAction(CCreatureAction_SheatheItemToInventory(*pcreature, 0, 100));
        CTCHeroRangedAttacks* ptc_ranged_attacks;
        if (pcreature->GetTC(&ptc_ranged_attacks)) {
            ptc_ranged_attacks->CancelAimingWeapon();
            ptc_ranged_attacks->ResetProjectileWeaponMode();
            pcreature->GetPlayer().RemoveMode(PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON);
        }
    }
}
