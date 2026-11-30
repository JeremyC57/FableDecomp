// CPlayer::InitModeQuestCompletionUI(EPlayerMode, CProcessedInput*)
// Leaf: ?InitModeQuestCompletionUI@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// NF545 (2026-11-30; item 1, NF542 screen score 2, port_onto_header R522-7): was ?InitModeQuestCompletionUI@CPlayer_Methods@@QAEXJPAVCProcessedInput@@@Z (the row-local
//   CPlayer_Methods carrier and reinterpret_cast views of the scoped_ptr<CInputProcess...> words); now defined on the real class of
//   engine/CPlayer.h (FABLE_RETAIL_PLAYER + FABLE_RETAIL_PLAYER_INPUTPROCESSES), each member through its scoped_ptr operator->, in the
//   landed real-header form of UninitModeQuickAccessMenu 0x00633A60 / UninitModeParalysed 0x00633830.
//   AddToInterface is CAInputProcess.h's slot-1 virtual (FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE, Ego_r.pdb ?AddToInterface@CAInputProcess@@UAE_NAAVCInputProcessManager@@@Z), called with *PlayerInterface
//   (engine/CGamePlayerInterface.h FABLE_RETAIL_EXPRESSION_FRAME: CGamePlayerInterface : CInputProcessManager).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00633B10, oracle length 33 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+100h] ; call CAInputProcess::RemoveFromInterface ; mov ecx,[esi+1D0h] ; mov edx,[esi+0Ch] ; mov eax,[ecx] ; push edx ; call [eax+4] ; pop esi ; ret 8
// engine/CPlayer.h (PDB): +0x0C PlayerInterface, +0x100 InputProcessMain_ptr, +0x1D0
// InputProcessQuestCompletionUI_ptr. Entering the quest-completion UI mode detaches the main input
// process (0x00A0D2D0, CAInputProcess::RemoveFromInterface) and attaches the quest-completion
// process to the player's interface through its virtual slot 1 (AddToInterface). Both arguments
// of this mode-init hook are unused.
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

void CPlayer::InitModeQuestCompletionUI(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessMain->RemoveFromInterface();
    InputProcessQuestCompletionUI->AddToInterface(*PlayerInterface);
}
