// CPlayer::UninitModeChargeUpWillSpell(EPlayerMode mode, CProcessedInput* input) -- leaving the will-spell charge-up mode: take the nine
//   third-person control input processes off the interface, drop creature mode 25 from the live controlled creature's mode manager, and
//   remove the player mode
// Leaf: ?UninitModeChargeUpWillSpell@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006361A0, 197 bytes, thiscall `ret 8`: RemoveFromInterface 0x00A0D2D0 on InputProcessControlCreature
//   (+0x104), ..ControlCreatureActivateZTarget (+0x188), ..RightStickLookAround (+0x170), ..ControlCreatureRightStick (+0x16C),
//   ..JumpingAndRolling (+0x17C), ..Block (+0x158), ..CreatureMovement (+0x150), ..WatchForWillChargeUpThirdPersonModeTermination (+0x1C4),
//   ..SpecialAbilities (+0x168); GetPControlledCreature 0x00487DC0, the null and dead (+0x91 bit 0) tests, the null-initialised GetTC for
//   TCI_ENTITY_MODE_MANAGER (0x31: bit 0x20000 of +0x24) then CTCCreatureModeManager::RemoveMode(25) 0x0073ABA0; then
//   CPlayer::RemoveMode(PLAYER_MODE_CHARGE_UP_WILL_SPELL = 0x23) 0x00634190.
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeChargeUpWillSpell@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer mode-table
//   initialiser 0x0121AF20 binds it (reloc_bindings.tsv).
// Model: engine/CPlayer.h (FABLE_RETAIL_PLAYER + _INPUTPROCESSES + _REMOVEMODE), engine/CThing.h GetTC, engine/CTCCreatureModeManager.h
//   (RemoveMode(unsigned long); creature mode ids are plain numbers, as in the landed K040 family), engine/CAInputProcess.h.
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
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
#include "engine/CInputProcessControlCreature.h"
#include "engine/CInputProcessControlCreatureActivateZTarget.h"
#include "engine/CInputProcessCameraLookAround.h"
#include "engine/CInputProcessControlCreatureRightStick.h"
#include "engine/CInputProcessJumpingAndRolling.h"
#include "engine/CInputProcessBlock.h"
#include "engine/CInputProcessCreatureMovement.h"
#include "engine/CInputProcessWatchForWillChargeUpThirdPersonModeTermination.h"
#include "engine/CInputProcessSpecialAbilities.h"

void CPlayer::UninitModeChargeUpWillSpell(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessControlCreature->RemoveFromInterface();
    InputProcessControlCreatureActivateZTarget->RemoveFromInterface();
    InputProcessRightStickLookAround->RemoveFromInterface();
    InputProcessControlCreatureRightStick->RemoveFromInterface();
    InputProcessJumpingAndRolling->RemoveFromInterface();
    InputProcessBlock->RemoveFromInterface();
    InputProcessCreatureMovement->RemoveFromInterface();
    InputProcessWatchForWillChargeUpThirdPersonModeTermination->RemoveFromInterface();
    InputProcessSpecialAbilities->RemoveFromInterface();
    CThingPlayerCreature* hero = GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCCreatureModeManager* modes = 0;
        hero->GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
        modes->RemoveMode(25);
    }
    RemoveMode(PLAYER_MODE_CHARGE_UP_WILL_SPELL);
}