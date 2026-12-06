// CPlayer::UninitModeNavigateInventory(EPlayerMode mode, CProcessedInput* input) -- leaving the inventory mode: close the player character's
//   CTCInventory (vtable slot 31 CloseInventory), stop the live controlled creature blocking, then take the hero-information-screens and
//   inventory input processes off the interface
// Leaf: ?UninitModeNavigateInventory@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00634B80, 175 bytes, thiscall `ret 8`: GetPItem 0x00A01B50 on PlayerCharacter (+0x34), the expanded
//   GetTC for TCI_INVENTORY (0x11: bit 0x20000 of +0x20; the out pointer starts null, `xor esi,esi`), `call [edx+7Ch]` (CloseInventory,
//   slot 31); GetPControlledCreature 0x00487DC0, the null and dead (+0x91 bit 0) tests, the null-initialised GetTC for TCI_COMBAT (0x30)
//   then CTCCombat::UnsetBlocking 0x007338A0; RemoveFromInterface 0x00A0D2D0 on InputProcessHeroInformationScreens (+0x138) and
//   InputProcessInventory (+0x110).
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeNavigateInventory@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer mode-table
//   initialiser 0x0121AF20 binds it (reloc_bindings.tsv). The Uninit partner of the inventory screens' landed UninitModeNavigateInventory<X>.
// Model: engine/CPlayer.h (FABLE_RETAIL_PLAYER + _INPUTPROCESSES), engine/CThing.h GetTC, engine/CTCInventory.h on
//   engine/NInventory_CTCInventoryBase.h (_VTABLE: CloseInventory slot 31), engine/CTCCombat.h (_FLAT_UNSETBLOCKING), engine/CAInputProcess.h.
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
#define FABLE_RETAIL_CTCCOMBAT_FLAT_UNSETBLOCKING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORY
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
#include "engine/CTCInventory.h"
#include "engine/CTCCombat.h"
#include "engine/CPlayer.h"
#include "engine/CInputProcessHeroInformationScreens.h"
#include "engine/CInputProcessInventory.h"

void CPlayer::UninitModeNavigateInventory(EPlayerMode mode, CProcessedInput* input)
{
    CTCInventory* inventory = 0;
    PlayerCharacter->GetTC(TCI_INVENTORY, &inventory);
    inventory->CloseInventory();
    CThingPlayerCreature* hero = GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCCombat* combat = 0;
        hero->GetTC(TCI_COMBAT, &combat);
        combat->UnsetBlocking();
    }
    InputProcessHeroInformationScreens->RemoveFromInterface();
    InputProcessInventory->RemoveFromInterface();
}