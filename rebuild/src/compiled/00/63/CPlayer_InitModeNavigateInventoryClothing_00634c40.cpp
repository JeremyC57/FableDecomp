// CPlayer::InitModeNavigateInventoryClothing(EPlayerMode mode, CProcessedInput* input) -- entering the Clothing hero-information screen mode: open the player
//   character's CTCInventoryClothing component (TCI_INVENTORY_CLOTHING, vtable slot 30 OpenInventory), put the hero-information-screens and InputProcessInventoryClothing input processes on
//   the player interface, then the alive check
// Leaf: ?InitModeNavigateInventoryClothing@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00634C40, 145 bytes, thiscall, `ret 8`: GetPItem 0x00A01B50 on PlayerCharacter (+0x34, kept in ebx), the
//   expanded GetTC (out pointer starts null), the slot-30 call, AddToInterface (CAInputProcess slot 1) on InputProcessHeroInformationScreens
//   (+0x138) and InputProcessInventoryClothing (+0x114) with *PlayerInterface (+0x0C), then IS_THING_ALIVE's GetPItem / Dead bit / GetPItem with the result unused.
// Identity: Ego_r.pdb + FableWin.pdb ?InitModeNavigateInventoryClothing@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer mode-table initialiser 0x0121AF20 binds it (reloc_bindings.tsv). Init partner of
//   UninitModeNavigateInventoryClothing 0x00634CE0; the same shape as the landed InitModeNavigateInventoryMapScreen 0x00634F60 (its alive tail written the same way).
// Model: engine/CPlayer.h (PlayerCharacter, the input-process scoped_ptrs, PlayerInterface), engine/CGamePlayerInterface.h (the
//   FABLE_RETAIL_EXPRESSION_FRAME class : CInputProcessManager, as the landed UninitModeQuestCompletionUI 0x00633B40), engine/CThing.h
//   GetTC (GETTC_EXPANDED) and IsDead, engine/CTCInventoryClothing.h on engine/NInventory_CTCInventoryBase.h (_VTABLE: OpenInventory slot 30).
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
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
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
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryClothing.h"
#include "engine/CPlayer.h"
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
#include "engine/CInputProcessHeroInformationScreens.h"
#include "engine/CInputProcessInventoryClothing.h"

void CPlayer::InitModeNavigateInventoryClothing(EPlayerMode mode, CProcessedInput* input)
{
    CTCInventoryClothing* inventory = 0;
    PlayerCharacter->GetTC(TCI_INVENTORY_CLOTHING, &inventory);
    inventory->OpenInventory();
    InputProcessHeroInformationScreens->AddToInterface(*PlayerInterface);
    InputProcessInventoryClothing->AddToInterface(*PlayerInterface);
    if (PlayerCharacter.GetPItem() && !PlayerCharacter->IsDead())
        PlayerCharacter.GetPItem();
}