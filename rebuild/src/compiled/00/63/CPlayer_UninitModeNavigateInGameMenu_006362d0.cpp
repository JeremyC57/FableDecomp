// CPlayer::UninitModeNavigateInGameMenu(EPlayerMode mode, CProcessedInput* input) -- leaving the in-game menu mode: if the controlled
//   creature is alive, close its in-game menu component and (still alive) stop it blocking; then take the in-game-menu input process off
//   the interface
// Leaf: ?UninitModeNavigateInGameMenu@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006362D0, 166 bytes, thiscall `ret 8`: GetPControlledCreature 0x00487DC0, the null and dead (+0x91
//   bit 0) tests, the expanded GetTC for TCI_IN_GAME_MENU (0xC6: bit 0x40 of +0x38, LowerBound 0x0040F020, end-or-greater choice) then
//   CTCInGameMenu::CloseInGameMenu 0x0047D78B; the dead test again, the null-initialised GetTC for TCI_COMBAT (0x30: bit 0x10000 of +0x24)
//   then CTCCombat::UnsetBlocking 0x007338A0; finally RemoveFromInterface 0x00A0D2D0 on InputProcessInGameMenu (+0x194).
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeNavigateInGameMenu@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer mode-table
//   initialiser 0x0121AF20 binds it (reloc_bindings.tsv).
// Model: engine/CPlayer.h (FABLE_RETAIL_PLAYER + _INPUTPROCESSES), engine/CThing.h GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED),
//   engine/CTCInGameMenu.h (new add-only _CLOSEINGAMEMENU: the declaration), engine/CTCCombat.h (_FLAT_UNSETBLOCKING),
//   engine/CAInputProcess.h RemoveFromInterface.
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
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_CLOSEINGAMEMENU
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInGameMenu.h"
#include "engine/CTCCombat.h"
#include "engine/CPlayer.h"
#include "engine/CInputProcessInGameMenu.h"

void CPlayer::UninitModeNavigateInGameMenu(EPlayerMode mode, CProcessedInput* input)
{
    CThingPlayerCreature* hero = GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCInGameMenu* menu;
        if (hero->GetTC(TCI_IN_GAME_MENU, &menu))
            menu->CloseInGameMenu();
        if (!hero->IsDead()) {
            CTCCombat* combat = 0;
            hero->GetTC(TCI_COMBAT, &combat);
            combat->UnsetBlocking();
        }
    }
    InputProcessInGameMenu->RemoveFromInterface();
}