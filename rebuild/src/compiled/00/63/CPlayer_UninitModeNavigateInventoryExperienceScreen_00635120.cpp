// CPlayer::UninitModeNavigateInventoryExperienceScreen(EPlayerMode mode, CProcessedInput* input) -- leaving the ExperienceScreen hero-information screen mode: close the player
//   character's CTCInventoryExperience component (TCI_INVENTORY_EXPERIENCE, vtable slot 31) and take the hero-information-screens and InputProcessInventoryExperienceScreen input processes off the interface
// Leaf: ?UninitModeNavigateInventoryExperienceScreen@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00635120, 99 bytes, thiscall, `ret 8`: GetPItem 0x00A01B50 on PlayerCharacter (+0x34), the expanded GetTC
//   (the UsingComponents bit, LowerBound 0x0040F020, the end-or-greater choice; the out pointer starts null: `xor esi,esi`), the slot-31
//   call, then RemoveFromInterface 0x00A0D2D0 on InputProcessHeroInformationScreens (+0x138) and InputProcessInventoryExperienceScreen (+0x12C).
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeNavigateInventoryExperienceScreen@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer mode-table initialiser 0x0121AF20 binds it (reloc_bindings.tsv), the Uninit
//   partner of the landed Init row of the same mode.
// Model: engine/CPlayer.h (FABLE_RETAIL_PLAYER + _INPUTPROCESSES: PlayerCharacter as CIntelligentPointer<CThingPlayerCreature>, the
//   input-process scoped_ptrs), engine/CThing.h GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED), engine/CTCInventoryExperience.h on engine/NInventory_CTCInventoryBase.h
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
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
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
#include "engine/CTCInventoryExperience.h"
#include "engine/CPlayer.h"
#include "engine/CInputProcessHeroInformationScreens.h"
#include "engine/CInputProcessInventoryExperienceScreen.h"

void CPlayer::UninitModeNavigateInventoryExperienceScreen(EPlayerMode mode, CProcessedInput* input)
{
    CTCInventoryExperience* inventory = 0;
    PlayerCharacter->GetTC(TCI_INVENTORY_EXPERIENCE, &inventory);
    inventory->CloseInventory();
    InputProcessHeroInformationScreens->RemoveFromInterface();
    InputProcessInventoryExperienceScreen->RemoveFromInterface();
}