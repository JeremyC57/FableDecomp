// CCreatureAction_CastWillEnflameSpell::FinishAction() -- base FinishAction; when the item removed for the cast is still alive: free the primary carry slot (a weapon is dropped, any other thing removed and returned to the inventory when no longer carried), put the item back into the carry slot of its CCarryableDef, refresh the sheathed weapons, end the melee flourish, refresh the creature mode and put the main player into aggressive mode; last, cancel the enflame move when its spell has not been released
// Leaf: ?FinishAction@CCreatureAction_CastWillEnflameSpell@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BA3C0, length 744 bytes, plain `ret`.
// Callees: CCombatActionBase::FinishAction 0x00859A20; CBaseIntelligentPointer constructor 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / destructor 0x00A01C10
//   (CIntelligentPointer<CThing> table 0x01238C6C); CVectorMap::LowerBound 0x0040F020 (the expanded GetTC); CTCCarrying::IsPrimarySlotFree 0x006A1270 /
//   GetThingInPrimarySlot 0x006A1440 / RemoveThing 0x006A19B0 / IsCarryingThing 0x006A1060 / RemoveThingFromPrimarySlot 0x006A1E00 / PutThingInCarrySlot 0x006A1F80;
//   CCreatureAction_DropWeapon::DropWeapon 0x00845CE0; CTCInventoryItem::ReturnToInventory 0x005D8E50; CDefClassBase::GetSubDef<CCarryableDef> 0x005CC10E;
//   CTCInventoryWeapons::RefreshSheathedWeapons 0x005C9962; CTCCombat::SetMeleeFlourishValid 0x00733E10; CTCCreatureModeManager::RefreshCurrentMode 0x0073A840;
//   CThing::GetPlayer 0x004C7A30; CPlayer::IsMainPlayer 0x00487520 / SetAggressiveMode 0x00487EB0; CTCWillEnflame::CancelMove 0x007A44C0.
// Shape: the results of the look-ups of CTCCarrying and CTCCreatureModeManager are not tested (retail reads the never-written pointer when they fail).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARRYABLEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLENFLAMESPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCCARRYING_PLAYERHIT_PASS26
#define FABLE_RETAIL_CTCCARRYING_PUTTHING
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REFRESHCURRENTMODE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_STLP_MULTIMAP_PASS22_ATMOS_ITERATION
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CCREATUREACTION_DROPWEAPON_DROPWEAPON_DECL
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISMAINPLAYER_OUTOFLINE
#define FABLE_RETAIL_CPLAYER_AGGRESSIVEMODE
#define FABLE_RETAIL_CTCWILLENFLAME_CAST_SETTERS
#define FABLE_RETAIL_CTCWILLENFLAME_CANCELMOVE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CCarryableDef.h"
#define FABLE_RETAIL_CCARRYABLEDEF_OWNER_PASS33   // the GetSubDef<CCarryableDef> copy takes the size-mode body of its home 0x005CC10E
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/ThingAlive.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/ECombatAbilityInterfaceType.h"
#include "engine/EWeaponClass.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CTCWillEnflame.h"
#include "engine/CPlayer.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DropWeapon.h"
#include "engine/CCreatureAction_CastWillEnflameSpell.h"

void CCreatureAction_CastWillEnflameSpell::FinishAction()
{
    CCombatActionBase::FinishAction();
    CIntelligentPointer<CThing> item = PItemRemoved;
    if (IS_THING_ALIVE(item)) {
        CTCCarrying* carrying;
        PCreature->GetTC(TCI_CARRYING, &carrying);
        if (!carrying->IsPrimarySlotFree()) {
            CThing* thing = carrying->GetThingInPrimarySlot();
            if (thing->HasTC(TCI_WEAPON))
                CCreatureAction_DropWeapon::DropWeapon(*thing, *carrying, *PCreature);
            else
                carrying->RemoveThing(*thing);
            CTCInventoryItem* inventoryItem;
            if (thing->GetTC(TCI_INVENTORY_ITEM, &inventoryItem)) {
                if (!carrying->IsCarryingThing(*thing))
                    inventoryItem->ReturnToInventory();
            }
            if (!carrying->IsPrimarySlotFree())
                carrying->RemoveThingFromPrimarySlot(false);
        }
        if (carrying->IsCarryingThing(*item))
            carrying->RemoveThing(*item);
        CDefPointer<const CCarryableDef> carryDef;
        item->PeekBaseDef().GetSubDef(&carryDef);
        carrying->PutThingInCarrySlot(*item, carryDef->ActiveCarrySlot, true);
        CTCInventoryWeapons* weapons;
        if (PCreature->GetTC(TCI_INVENTORY_WEAPONS, &weapons))
            weapons->RefreshSheathedWeapons();
        CTCCombat* combat;
        if (PCreature->GetTC(TCI_COMBAT, &combat))
            combat->SetMeleeFlourishValid(false);
        CTCCreatureModeManager* modes;
        PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
        modes->RefreshCurrentMode();
        if (PCreature->GetPlayer().IsMainPlayer())
            PCreature->GetPlayer().SetAggressiveMode(true);
    }
    CTCWillEnflame* enflame;
    if (PCreature->GetTC(TCI_WILL_ENFLAME, &enflame)) {
        if (!enflame->HasSpellBeenReleased())
            enflame->CancelMove();
    }
}
