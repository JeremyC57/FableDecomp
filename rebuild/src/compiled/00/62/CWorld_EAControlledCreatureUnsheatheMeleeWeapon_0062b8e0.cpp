// CWorld::EAControlledCreatureUnsheatheMeleeWeapon(const CGameEvent*) -- the unsheathe-melee-weapon event: ignored in view-hero mode or
//   while a special ability holds its mutex; if the event asks for it and a melee weapon is already in the hero's primary slot, the hero
//   sheathes instead; else, if the hero may use weapons and has a live active melee weapon, the hero unsheathes it; then the player GUI's
//   target-info drawer is told, and the player leaves the projectile-weapon mode
// Leaf: ?EAControlledCreatureUnsheatheMeleeWeapon@CWorld@@QAEXPBVCGameEvent@@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062B8E0, 642 bytes, `ret 4`, /GS cookie (0x0139C8A8 into the top of the 0xF4 frame).
// Identity: Ego_r.pdb + FableWin.pdb ?EAControlledCreatureUnsheatheMeleeWeapon@CWorld@@QAEXPBVCGameEvent@@@Z (tier 1b: bound by landed
//   callers).
// Callees: CWorld::GetPlayer 0x0049D850 (three times), CPlayer::HasMode 0x00634160 / PeekPControlledCreature 0x00487DD0 (twice) /
//   GetPControlledCreature 0x00487DC0 / RemoveMode 0x00634190, CGameEvent::GetDataPackage 0x009F17A0, CGameEventDataPackage::GetData
//   0x009F18F0 (inline GetUBYTE), CVectorMap::LowerBound const 0x004365B0 / non-const 0x0040F020 (the inline PeekTC / GetTC:
//   TCI_SPECIAL_ABILITIES, TCI_CARRYING, TCI_WEAPON, TCI_HERO, TCI_INVENTORY_WEAPONS), CTCCarrying::GetThingInPrimarySlot 0x006A1440,
//   CTCWeapon::IsMeleeWeapon 0x005DAA00, CWorld::EAControlledCreatureSheatheWeapon 0x0062B7C0, CBaseIntelligentPointer::GetPItem
//   0x00A01B50 (inline CTCInventoryWeapons::GetActiveMeleeWeapon, +0x134), the CCreatureAction_UnsheatheItemFromInventory ctor 0x006A0150
//   / dtor 0x005CC091, CThingCreatureBase::SetCurrentAction 0x006644F0, CPlayerGui::OnEventUnsheatheWeapon 0x004379A0 (Ego_r 0x0044A680 +
//   FableWin 0x01A80740; on the singleton CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass 0x013B8790).
// Form: the landed sibling EAControlledCreatureUnsheatheRangedWeapon 0x0062BB70 (same checks, the melee weapon in place of the ranged one).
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
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE_TYPED_READERS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCSPECIALABILITIES
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_CTCHERO_WEAPONUSE
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_ACTIVEMELEE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_ONEVENTUNSHEATHEWEAPON_DECL
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CGameEventDataPackage.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCHero.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_UnsheatheItemFromInventory.h"
#include "engine/CPlayerGui.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"

void CWorld::EAControlledCreatureUnsheatheMeleeWeapon(const CGameEvent* event)
{
    CPlayer& view_player = *GetPlayer(event->GetPlayerNumber());
    if (view_player.HasMode(PLAYER_MODE_VIEW_HERO))
        return;
    const CPlayer* controller = GetPlayer(event->GetPlayerNumber());
    const CThingPlayerCreature* controlled = controller->PeekPControlledCreature();
    const CTCSpecialAbilities* abilities;
    if (controlled && !controlled->IsDead() &&
        controller->PeekPControlledCreature()->PeekTC(TCI_SPECIAL_ABILITIES, &abilities) && abilities->GetAbilityMutexLock())
        return;
    CPlayer* player = GetPlayer(event->GetPlayerNumber());
    CThingPlayerCreature* hero = player->GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        CGameEventDataPackage package;
        event->GetDataPackage(&package);
        if (package.GetUBYTE() == 1) {
            CTCCarrying* carrying;
            if (hero->GetTC(TCI_CARRYING, &carrying)) {
                CThing* item = carrying->GetThingInPrimarySlot();
                const CTCWeapon* weapon;
                if (item && !item->IsDead() && item->PeekTC(TCI_WEAPON, &weapon) && weapon->IsMeleeWeapon()) {
                    EAControlledCreatureSheatheWeapon(event);
                    return;
                }
            }
        }
        const CTCHero* tchero;
        if (hero->PeekTC(TCI_HERO, &tchero) && tchero->IsWeaponUseAllowed()) {
            const CTCInventoryWeapons* weapons;
            hero->PeekTC(TCI_INVENTORY_WEAPONS, &weapons);
            CThing* melee = weapons->GetActiveMeleeWeapon();
            if (melee && !melee->IsDead())
                hero->SetCurrentAction(CCreatureAction_UnsheatheItemFromInventory(*hero, *melee, 0, 150));
        }
        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().OnEventUnsheatheWeapon();
    }
    player->RemoveMode(PLAYER_MODE_USE_PROJECTILE_WEAPON);
}