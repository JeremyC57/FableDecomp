// Grade: RELOCATION_MATCH (Fable landing 2026-10-19 after the Codex review hold: test exercises a hand-written stand-in, not the candidate)
// Leaf: ?UninitModeControlCreature@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// NF545 (2026-11-30; item 1, NF542 screen score 2, port_onto_header R522-7): was ?UninitModeControlCreature@CPlayer_Methods@@QAEXJPAVCProcessedInput@@@Z (the row-local
//   CPlayer_Methods carrier and reinterpret_cast views of the scoped_ptr<CInputProcess...> words); now defined on the real class of
//   engine/CPlayer.h (FABLE_RETAIL_PLAYER + FABLE_RETAIL_PLAYER_INPUTPROCESSES), each member through its scoped_ptr operator->, in the
//   landed real-header form of UninitModeQuickAccessMenu 0x00633A60 / UninitModeParalysed 0x00633830.
// CPlayer::UninitModeControlCreature(EPlayerMode, CProcessedInput*) -- remove all control-mode input processes from the interface
// Retail: Fable.exe (TLC, VC7.1) @ 0x00633420, 208 bytes. The eighteen calls are the non-virtual
// CAInputProcess::RemoveFromInterface @ 0x00A0D2D0 (manifest), in the retail member order.
// Layout: engine/CPlayer.h (the scoped_ptr<CInputProcess*> members); CPlayer_Methods is the lane's method-carrier
// convention for generated data-only headers (see the landed CPlayer::InitModeControlFreeCamera 0x006335E0).
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPlayer.h"
#include "engine/CInputProcessControlCreature.h"
#include "engine/CInputProcessControlCreatureActivateZTarget.h"
#include "engine/CInputProcessControlCreatureRightStick.h"
#include "engine/CInputProcessCameraLookAround.h"
#include "engine/CInputProcessCycleSpecialCameraModes.h"
#include "engine/CInputProcessCreatureMovement.h"
#include "engine/CInputProcessUseEnvironment.h"
#include "engine/CInputProcessBlock.h"
#include "engine/CInputProcessDebugControls.h"
#include "engine/CInputProcessQuickAccessItems.h"
#include "engine/CInputProcessCombat.h"
#include "engine/CInputProcessSpecialAbilities.h"
#include "engine/CInputProcessJumpingAndRolling.h"
#include "engine/CInputProcessSetRangedWeaponMode.h"
#include "engine/CInputProcessSetRangedWeaponThirdPersonMode.h"
#include "engine/CInputProcessQuickAccessMenu.h"
#include "engine/CInputProcessCreatureMovementWatchForControlAngleChange.h"
#include "engine/CInputProcessToggleViewHeroMode.h"

void CPlayer::UninitModeControlCreature(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessControlCreature->RemoveFromInterface();
    InputProcessControlCreatureActivateZTarget->RemoveFromInterface();
    InputProcessControlCreatureRightStick->RemoveFromInterface();
    InputProcessRightStickLookAround->RemoveFromInterface();
    InputProcessCycleSpecialCameraModes->RemoveFromInterface();
    InputProcessCreatureMovement->RemoveFromInterface();
    InputProcessUseEnvironment->RemoveFromInterface();
    InputProcessBlock->RemoveFromInterface();
    InputProcessDebugControls->RemoveFromInterface();
    InputProcessQuickAccessItems->RemoveFromInterface();
    InputProcessCombat->RemoveFromInterface();
    InputProcessSpecialAbilities->RemoveFromInterface();
    InputProcessJumpingAndRolling->RemoveFromInterface();
    InputProcessSetRangedWeaponMode->RemoveFromInterface();
    InputProcessSetRangedWeaponThirdPerson->RemoveFromInterface();
    InputProcessQuickAccessMenu->RemoveFromInterface();
    InputProcessWatchForControlAngleChange->RemoveFromInterface();
    InputProcessToggleViewHeroMode->RemoveFromInterface();
}
