// CPlayer::UninitModeQuestCompletionUI(EPlayerMode mode, CProcessedInput* input) -- leaving the quest-completion UI mode re-attaches the main input process to the player's interface and detaches the quest-completion process
// Leaf: ?UninitModeQuestCompletionUI@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// NF545 (2026-11-30; item 1, NF542 screen score 2, port_onto_header R522-7): was ?UninitModeQuestCompletionUI@CPlayer_Methods@@QAEXJPAVCProcessedInput@@@Z (the row-local
//   CPlayer_Methods carrier and reinterpret_cast views of the scoped_ptr<CInputProcess...> words); now defined on the real class of
//   engine/CPlayer.h (FABLE_RETAIL_PLAYER + FABLE_RETAIL_PLAYER_INPUTPROCESSES), each member through its scoped_ptr operator->, in the
//   landed real-header form of UninitModeQuickAccessMenu 0x00633A60 / UninitModeParalysed 0x00633830.
//   AddToInterface is CAInputProcess.h's slot-1 virtual (FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE, Ego_r.pdb ?AddToInterface@CAInputProcess@@UAE_NAAVCInputProcessManager@@@Z), called with *PlayerInterface
//   (engine/CGamePlayerInterface.h FABLE_RETAIL_EXPRESSION_FRAME: CGamePlayerInterface : CInputProcessManager).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00633B40, length 33 bytes.
// Identity: Ego_r.pdb `?UninitModeQuestCompletionUI@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z`.
// Callees: the main process's virtual AddToInterface(CGamePlayerInterface*) (slot 1, `call [eax+4]`),
// CAInputProcess::RemoveFromInterface @ 0x00A0D2D0 (non-virtual).
// Shape: the mirror of the landed CPlayer::InitModeQuestCompletionUI (0x00633B10): engine/CPlayer.h
// members PlayerInterface +0x0C, InputProcessMain_ptr +0x100, InputProcessQuestCompletionUI_ptr
// +0x1D0; both hook arguments unused (`ret 8`).
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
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
#include "engine/CInputProcessMain.h"
#include "engine/CInputProcessQuestCompletionUI.h"

void CPlayer::UninitModeQuestCompletionUI(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessMain->AddToInterface(*PlayerInterface);
    InputProcessQuestCompletionUI->RemoveFromInterface();
}
