// CPlayer::UninitModeNavigateInventoryMagicScreen(EPlayerMode mode, CProcessedInput* input) -- leaving the MagicScreen hero-information screen mode: close the player
//   character's CTCInventoryMagic component (TCI_INVENTORY_MAGIC, vtable slot 31) and take the hero-information-screens and InputProcessInventoryMagicScreen input processes off the interface
// Leaf: ?UninitModeNavigateInventoryMagicScreen@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00635450, 99 bytes, thiscall, `ret 8`: GetPItem 0x00A01B50 on PlayerCharacter (+0x34), the expanded GetTC
//   (the UsingComponents bit, LowerBound 0x0040F020, the end-or-greater choice; the out pointer starts null: `xor esi,esi`), the slot-31
//   call, then RemoveFromInterface 0x00A0D2D0 on InputProcessHeroInformationScreens (+0x138) and InputProcessInventoryMagicScreen (+0x128).
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeNavigateInventoryMagicScreen@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer mode-table initialiser 0x0121AF20 binds it (reloc_bindings.tsv), the Uninit
//   partner of the landed Init row of the same mode.
// Model: engine/CPlayer.h (FABLE_RETAIL_PLAYER + _INPUTPROCESSES: PlayerCharacter as CIntelligentPointer<CThingPlayerCreature>, the
//   input-process scoped_ptrs), engine/CThing.h GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED), engine/CTCInventoryMagic.h on engine/NInventory_CTCInventoryBase.h
//   (_VTABLE: CloseInventory at slot 31), engine/CAInputProcess.h RemoveFromInterface.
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
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ETCInterfaceType.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryMagic.h"
#include "engine/CPlayer.h"
#include "engine/CInputProcessHeroInformationScreens.h"
#include "engine/CInputProcessInventoryMagicScreen.h"

void CPlayer::UninitModeNavigateInventoryMagicScreen(EPlayerMode mode, CProcessedInput* input)
{
    CTCInventoryMagic* inventory = 0;
    PlayerCharacter->GetTC(TCI_INVENTORY_MAGIC, &inventory);
    inventory->CloseInventory();
    InputProcessHeroInformationScreens->RemoveFromInterface();
    InputProcessInventoryMagicScreen->RemoveFromInterface();
}