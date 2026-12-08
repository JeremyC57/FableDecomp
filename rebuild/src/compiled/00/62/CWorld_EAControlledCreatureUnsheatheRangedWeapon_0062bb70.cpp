// CWorld::EAControlledCreatureUnsheatheRangedWeapon(const CGameEvent*) -- the unsheathe-ranged-weapon event: ignored in view-hero mode
//   or while a special ability holds its mutex; with a projectile weapon already in the hero's primary slot it sheathes instead; else, if
//   the hero may use weapons and has a live active ranged weapon, the hero unsheathes it
// Leaf: ?EAControlledCreatureUnsheatheRangedWeapon@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062BB70, 519 bytes, `ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ?EAControlledCreatureUnsheatheRangedWeapon@CWorld@@QAEXPBVCGameEvent@@@Z (tier 1b: bound by landed
//   callers).
// Callees: CWorld::GetPlayer 0x0049D850 (three times), CPlayer::HasMode 0x00634160 / PeekPControlledCreature 0x00487DD0 (twice) /
//   GetPControlledCreature 0x00487DC0, CVectorMap::LowerBound const 0x004365B0 / non-const 0x0040F020 (the inline PeekTC / GetTC:
//   TCI_SPECIAL_ABILITIES, TCI_CARRYING, TCI_WEAPON, TCI_HERO, TCI_INVENTORY_WEAPONS), CTCCarrying::GetThingInPrimarySlot 0x006A1440,
//   CTCWeapon::IsProjectileWeapon 0x005DAA40, CWorld::EAControlledCreatureSheatheWeapon 0x0062B7C0, CBaseIntelligentPointer::GetPItem
//   0x00A01B50 (inline CTCInventoryWeapons::GetActiveRangedWeapon, +0x141), the CCreatureAction_UnsheatheItemFromInventory ctor
//   0x006A0150 / dtor 0x005CC091, CThingCreatureBase::SetCurrentAction 0x006644F0.
// Inline: CTCSpecialAbilities::GetAbilityMutexLock (+0x0C), CTCHero::IsWeaponUseAllowed (+0x0C), CThing::IsDead (+0x91 bit 0).
// Shape: the inventory-weapons lookup is unchecked (retail's miss arm reads the never-written out pointer, which shares the key's word):
//   GetTC<CTCInventoryWeapons> without the result test, as FableWin's reference-returning GetTC<T>.
// Model: the landed EA siblings and 0x005CA68E CTCInventoryWeapons::SetupActiveWeaponsOnCarrier; existing headers and opt-ins only.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCSPECIALABILITIES
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_CTCHERO_WEAPONUSE
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_ACTIVERANGED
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
#include "engine/CTCWeapon.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCHero.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_UnsheatheItemFromInventory.h"

void CWorld::EAControlledCreatureUnsheatheRangedWeapon(const CGameEvent* event)
{
    CPlayer& view_player = *GetPlayer(event->GetPlayerNumber());
    if (view_player.HasMode(PLAYER_MODE_VIEW_HERO))
        return;
    const CPlayer* player = GetPlayer(event->GetPlayerNumber());
    const CThingPlayerCreature* controlled = player->PeekPControlledCreature();
    const CTCSpecialAbilities* abilities;
    if (controlled && !controlled->IsDead() &&
        player->PeekPControlledCreature()->PeekTC(TCI_SPECIAL_ABILITIES, &abilities) && abilities->GetAbilityMutexLock())
        return;
    CThingPlayerCreature* hero = GetPlayer(event->GetPlayerNumber())->GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCCarrying* carrying;
        if (hero->GetTC(TCI_CARRYING, &carrying)) {
            CThing* item = carrying->GetThingInPrimarySlot();
            const CTCWeapon* weapon;
            if (item && !item->IsDead() && item->PeekTC(TCI_WEAPON, &weapon) && weapon->IsProjectileWeapon()) {
                EAControlledCreatureSheatheWeapon(event);
                return;
            }
        }
        const CTCHero* tchero;
        if (hero->PeekTC(TCI_HERO, &tchero) && tchero->IsWeaponUseAllowed()) {
            const CTCInventoryWeapons* weapons;
            hero->PeekTC(TCI_INVENTORY_WEAPONS, &weapons);
            CThing* ranged = weapons->GetActiveRangedWeapon();
            if (ranged && !ranged->IsDead())
                hero->SetCurrentAction(CCreatureAction_UnsheatheItemFromInventory(*hero, *ranged, 0, 150));
        }
    }
}