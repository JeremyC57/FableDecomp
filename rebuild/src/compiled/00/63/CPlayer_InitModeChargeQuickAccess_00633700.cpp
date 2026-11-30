// CPlayer::InitModeChargeQuickAccess(EPlayerMode mode, CProcessedInput* input) -- entering the charge/quick-access mode attaches the quick-access, right-stick creature, right-stick look-around, special-camera-cycle and debug input processes to the player's interface
// Leaf: ?InitModeChargeQuickAccess@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// NF545 (2026-11-30; item 1, NF542 screen score 2, port_onto_header R522-7): was ?InitModeChargeQuickAccess@CPlayer_Methods@@QAEXJPAVCProcessedInput@@@Z (the row-local
//   CPlayer_Methods carrier and reinterpret_cast views of the scoped_ptr<CInputProcess...> words); now defined on the real class of
//   engine/CPlayer.h (FABLE_RETAIL_PLAYER + FABLE_RETAIL_PLAYER_INPUTPROCESSES), each member through its scoped_ptr operator->, in the
//   landed real-header form of UninitModeQuickAccessMenu 0x00633A60 / UninitModeParalysed 0x00633830.
//   AddToInterface is CAInputProcess.h's slot-1 virtual (FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE, Ego_r.pdb ?AddToInterface@CAInputProcess@@UAE_NAAVCInputProcessManager@@@Z), called with *PlayerInterface
//   (engine/CGamePlayerInterface.h FABLE_RETAIL_EXPRESSION_FRAME: CGamePlayerInterface : CInputProcessManager).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00633700, length 82 bytes.
// Identity: Ego_r.pdb `?InitModeChargeQuickAccess@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z`.
// Callees: each input process's virtual AddToInterface(CGamePlayerInterface*) (slot 1, `call [eax+4]`).
// Shape: engine/CPlayer.h members (PlayerInterface +0x0C, InputProcessDebugControls_ptr +0x15C,
// InputProcessQuickAccessItems_ptr +0x160, InputProcessControlCreatureRightStick_ptr +0x16C,
// InputProcessRightStickLookAround_ptr +0x170, InputProcessCycleSpecialCameraModes_ptr +0x174), the
// landed CPlayer::InitModeQuestCompletionUI (0x00633B10) pattern: the scoped_ptr's object goes to
// ecx first, PlayerInterface is re-read for every call, both hook arguments are unused (`ret 8`).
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
#include "engine/CInputProcessQuickAccessItems.h"
#include "engine/CInputProcessControlCreatureRightStick.h"
#include "engine/CInputProcessCameraLookAround.h"
#include "engine/CInputProcessCycleSpecialCameraModes.h"
#include "engine/CInputProcessDebugControls.h"

void CPlayer::InitModeChargeQuickAccess(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessQuickAccessItems->AddToInterface(*PlayerInterface);
    InputProcessControlCreatureRightStick->AddToInterface(*PlayerInterface);
    InputProcessRightStickLookAround->AddToInterface(*PlayerInterface);
    InputProcessCycleSpecialCameraModes->AddToInterface(*PlayerInterface);
    InputProcessDebugControls->AddToInterface(*PlayerInterface);
}
