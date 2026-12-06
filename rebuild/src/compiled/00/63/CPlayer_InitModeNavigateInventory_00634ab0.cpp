// CPlayer::InitModeNavigateInventory(EPlayerMode mode, CProcessedInput* input) -- entering the inventory mode: open the player character's
//   CTCInventory (vtable slot 30 OpenInventory), put the hero-information-screens and inventory input processes on the player interface,
//   then cancel the live player character's ranged-weapon aiming
// Leaf: ?InitModeNavigateInventory@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00634AB0, 204 bytes, thiscall `ret 8`: GetPItem 0x00A01B50 on PlayerCharacter (+0x34), the expanded GetTC
//   for TCI_INVENTORY (0x11; the out pointer starts null, `xor edi,edi`), `call [edx+78h]` (OpenInventory, slot 30); AddToInterface (slot 1)
//   of InputProcessHeroInformationScreens (+0x138) and InputProcessInventory (+0x110) on PlayerInterface (+0x0C); then GetPItem null and dead
//   tests, a discarded GetPItem, and the expanded GetTC for TCI_HERO_RANGED_ATTACKS (0x81: bit 0x2 of +0x30) then
//   CTCHeroRangedAttacks::CancelAimingWeapon 0x00789FF0.
// Identity: Ego_r.pdb + FableWin.pdb ?InitModeNavigateInventory@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer mode-table
//   initialiser 0x0121AF20 binds it (reloc_bindings.tsv). Same opening as the landed InitModeNavigateInventory<X> rows (agent DEF b12).
// Model: engine/CPlayer.h (FABLE_RETAIL_PLAYER + _INPUTPROCESSES), engine/CThing.h GetTC, engine/CTCInventory.h on
//   engine/NInventory_CTCInventoryBase.h (_VTABLE: OpenInventory slot 30), engine/CTCHeroRangedAttacks.h (FABLE_RETAIL_FIRE_RANGED_WEAPON:
//   CancelAimingWeapon), engine/CAInputProcess.h AddToInterface.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDISKFILEWIN32
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_map.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventory.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CPlayer.h"
#include "engine/CInputProcessHeroInformationScreens.h"
#include "engine/CInputProcessInventory.h"
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"

void CPlayer::InitModeNavigateInventory(EPlayerMode mode, CProcessedInput* input)
{
    CTCInventory* inventory = 0;
    PlayerCharacter->GetTC(TCI_INVENTORY, &inventory);
    inventory->OpenInventory();
    InputProcessHeroInformationScreens->AddToInterface(*PlayerInterface);
    InputProcessInventory->AddToInterface(*PlayerInterface);
    if (PlayerCharacter.GetPItem() && !PlayerCharacter->IsDead()) {
        PlayerCharacter.GetPItem();
        CTCHeroRangedAttacks* ranged;
        if (PlayerCharacter->GetTC(TCI_HERO_RANGED_ATTACKS, &ranged))
            ranged->CancelAimingWeapon();
    }
}