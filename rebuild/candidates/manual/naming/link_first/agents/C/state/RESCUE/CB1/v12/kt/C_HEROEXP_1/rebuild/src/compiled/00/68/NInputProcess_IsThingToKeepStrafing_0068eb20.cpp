// NInputProcess::IsThingToKeepStrafing(const CThingPlayerCreature& creature) -- true while the hero draws or loads a projectile weapon outside spell mode, or while the weapon loads by itself
// Leaf: ?IsThingToKeepStrafing@NInputProcess@@YI_NABVCThingPlayerCreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0068EB20, 380 bytes, __fastcall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CTCCarrying::GetThingInPrimarySlot 0x006A1440, CTCWeapon::IsProjectileWeapon 0x005DAA40, IsProjectileWeaponAutoLoading 0x005DA950, IsProjectileWeaponLoaded 0x005DA980,
//   CGamePlayerInterface::IsGameActionEventInQueue 0x00446B10, CThing::PeekPlayer 0x004C7A10, CThingCreatureBase::IsPerformingAnyAction 0x006622A0.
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
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISSPELLMODE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_LOADING
#define FABLE_RETAIL_CTCWEAPON_AUTOLOADING
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTCHERORANGEDATTACKS_STATE_INLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPPLAYERINTERFACE
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/EGameAction.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/CMainGameComponent.h"

namespace NInputProcess {

bool FABLE_FASTCALL IsThingToKeepStrafing(const CThingPlayerCreature& creature)
{
    const CTCCarrying* ptc_carrying;
    creature.PeekTC(TCI_CARRYING, &ptc_carrying);
    const CThing* pthing = ptc_carrying->GetThingInPrimarySlot();
    bool has_projectile_weapon = false;
    const CTCWeapon* ptc_weapon = 0;
    if (pthing && !pthing->IsDead() && pthing->PeekTC(TCI_WEAPON, &ptc_weapon) && ptc_weapon->IsProjectileWeapon())
        has_projectile_weapon = true;
    const CTCHeroRangedAttacks* ptc_ranged_attacks = 0;
    creature.PeekTC(&ptc_ranged_attacks);
    bool firing = false;
    if (ptc_ranged_attacks->IsInProcessOfFiringRangedWeapon())
        firing = true;
    bool loading = false;
    if (ptc_ranged_attacks->IsLoadingRangedWeapon())
        loading = true;
    const CGamePlayerInterface* pplayer_interface = CMainGameComponent::Get()->GetPPlayerInterface();
    bool fire_in_queue = pplayer_interface->IsGameActionEventInQueue(GAME_ACTION_FIRE_RANGED_WEAPON, (EInputButtonEventType)2, creature.PeekPlayer().GetJoystickDeviceNumber());
    const CPlayer& player = creature.PeekPlayer();
    if (has_projectile_weapon && !player.IsSpellMode()) {
        if (fire_in_queue || firing || loading || creature.IsPerformingAnyAction())
            return true;
    }
    if (ptc_weapon && ptc_weapon->IsProjectileWeaponAutoLoading() && !ptc_weapon->IsProjectileWeaponLoaded())
        return true;
    return false;
}

}
