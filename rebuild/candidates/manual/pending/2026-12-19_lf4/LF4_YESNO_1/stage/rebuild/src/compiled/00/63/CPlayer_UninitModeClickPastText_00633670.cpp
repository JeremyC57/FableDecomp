// CPlayer::UninitModeYesNoQuestion(EPlayerMode mode, CProcessedInput* input) -- leaving the yes/no question mode detaches the yes/no question and right-stick look-around input processes from the player's interface
// Leaf: ?UninitModeYesNoQuestion@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00633670, oracle length 29 bytes, thiscall `ret 8`.
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+144h] ; call CAInputProcess::RemoveFromInterface 0x00A0D2D0 ;
//   mov ecx,[esi+170h] ; call 0x00A0D2D0 ; pop esi ; ret 8
// Name (LF4 link-first, 2026-12-19): Ego_r.pdb 0x00553C30 + FableWin.pdb 0x01F638D0 ?UninitModeYesNoQuestion@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
//   (private, declared in engine/CPlayer.h). The CPlayer mode-table initialiser (the landed row at 0x0121AF20, store at 0x0121B169) binds
//   0x00633670 under it, and no object defined that spelling (an unresolved external at the link). The body removes exactly the two
//   processes the yes/no question mode attaches. Was a made-up name on a method-carrier view (LF1 report: 0x006334F0 is the real
//   UninitModeClickPastText).
// Form: engine/CPlayer.h retail branch, the scoped_ptr members (InputProcessYesNoQuestion +0x144, InputProcessRightStickLookAround +0x170),
//   as the landed sibling CPlayer::UninitModeBerserk 0x006339B0; both mode arguments unused.
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPlayer.h"
#include "engine/CInputProcessYesNoQuestion.h"
#include "engine/CInputProcessCameraLookAround.h"

void CPlayer::UninitModeYesNoQuestion(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessYesNoQuestion->RemoveFromInterface();
    InputProcessRightStickLookAround->RemoveFromInterface();
}
