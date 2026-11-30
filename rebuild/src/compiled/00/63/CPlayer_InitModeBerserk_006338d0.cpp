// Grade: MATCH (Fable landing 2026-10-19 after the Codex review hold: test exercises a hand-written stand-in, not the candidate)
// Leaf: ?InitModeBerserk@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// NF545 (2026-11-30; item 1, NF542 screen score 2, port_onto_header R522-7): was ?InitModeBerserk@CPlayer_Methods@@QAEXJPAVCProcessedInput@@@Z (the row-local
//   CPlayer_Methods carrier and reinterpret_cast views of the scoped_ptr<CInputProcess...> words); now defined on the real class of
//   engine/CPlayer.h (FABLE_RETAIL_PLAYER + FABLE_RETAIL_PLAYER_INPUTPROCESSES), each member through its scoped_ptr operator->, in the
//   landed real-header form of UninitModeQuickAccessMenu 0x00633A60 / UninitModeParalysed 0x00633830.
//   AddToInterface is CAInputProcess.h's slot-1 virtual (FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE, Ego_r.pdb ?AddToInterface@CAInputProcess@@UAE_NAAVCInputProcessManager@@@Z), called with *PlayerInterface
//   (engine/CGamePlayerInterface.h FABLE_RETAIL_EXPRESSION_FRAME: CGamePlayerInterface : CInputProcessManager).
// CPlayer::InitModeBerserk(EPlayerMode, CProcessedInput*) -- attach the berserk mode's input processes to the player interface
// Retail: Fable.exe (TLC, VC7.1) @ 0x006338D0, 224 bytes. Each process gets the virtual
// CAInputProcess::AddToInterface(CGamePlayerInterface*) call (vtable slot 1), with PlayerInterface passed as its argument.
// Layout: engine/CPlayer.h (the scoped_ptr<CInputProcess*> members, PlayerInterface +0x0C); CPlayer_Methods is the lane's
// method-carrier convention for generated data-only headers (see the landed CPlayer::InitModeControlFreeCamera 0x006335E0).
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPlayer.h"
class CEnginePrimitivePrepareInfo;                     // CInputProcessManager::PreparePrimitivesForEngine's parameter
#include "engine/CGamePlayerInterface.h"
#include "engine/CInputProcessControlCreature.h"
#include "engine/CInputProcessControlCreatureActivateZTarget.h"
#include "engine/CInputProcessControlCreatureRightStick.h"
#include "engine/CInputProcessCameraLookAround.h"
#include "engine/CInputProcessCycleSpecialCameraModes.h"
#include "engine/CInputProcessCreatureMovement.h"
#include "engine/CInputProcessBlock.h"
#include "engine/CInputProcessDebugControls.h"
#include "engine/CInputProcessQuickAccessItems.h"
#include "engine/CInputProcessCombat.h"
#include "engine/CInputProcessUseRangedWeapon.h"
#include "engine/CInputProcessSpecialAbilities.h"
#include "engine/CInputProcessJumpingAndRolling.h"
#include "engine/CInputProcessSetRangedWeaponMode.h"

void CPlayer::InitModeBerserk(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessControlCreature->AddToInterface(*PlayerInterface);
    InputProcessControlCreatureActivateZTarget->AddToInterface(*PlayerInterface);
    InputProcessControlCreatureRightStick->AddToInterface(*PlayerInterface);
    InputProcessRightStickLookAround->AddToInterface(*PlayerInterface);
    InputProcessCycleSpecialCameraModes->AddToInterface(*PlayerInterface);
    InputProcessCreatureMovement->AddToInterface(*PlayerInterface);
    InputProcessBlock->AddToInterface(*PlayerInterface);
    InputProcessDebugControls->AddToInterface(*PlayerInterface);
    InputProcessQuickAccessItems->AddToInterface(*PlayerInterface);
    InputProcessCombat->AddToInterface(*PlayerInterface);
    InputProcessUseRangedWeapon->AddToInterface(*PlayerInterface);
    InputProcessSpecialAbilities->AddToInterface(*PlayerInterface);
    InputProcessJumpingAndRolling->AddToInterface(*PlayerInterface);
    InputProcessSetRangedWeaponMode->AddToInterface(*PlayerInterface);
}
