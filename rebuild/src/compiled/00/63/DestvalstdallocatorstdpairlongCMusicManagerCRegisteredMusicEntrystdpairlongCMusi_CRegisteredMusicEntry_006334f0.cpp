// CPlayer::UninitModeClickPastText(EPlayerMode mode, CProcessedInput* input) -- leave the mode: take the click-past-text (+0x140) and cut-scene (+0x1a4) input processes off the player interface
// Leaf: ?UninitModeClickPastText@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006334F0: `push esi ; mov esi,ecx ; mov ecx,[esi+140h] ; call 0x00A0D2D0 ; mov ecx,[esi+1A4h] ; call 0x00A0D2D0 ; pop esi ; ret 8`.
// Identity: Ego_r.pdb 0x00553AA0 + FableWin.pdb 0x01F5CD10 ?UninitModeClickPastText@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z (private; one of the PlayerModeInfo
//   Init/Uninit members, engine/CPlayer.h). Ego_r places UninitModeClickPastText / UninitModeCutScene 0x20 apart (0x00553AA0 / 0x00553AC0), as retail
//   0x006334F0 / 0x00633510; the landed caller 0x0121AF20 (CPlayer's PlayerModeInfo dynamic initializer) binds this exact spelling here
//   (rebuild/oracles/reloc_bindings.tsv). The two bodies are byte-identical in retail (both modes drop both processes).
//   Was the stand-in Owner::_Dest_val_helper (a propagated STL label).
// Body: InputProcessClickPastText / InputProcessCutScene (boost::scoped_ptr, Ego_r +0x140 / +0x1A4) ->RemoveFromInterface() (CAInputProcess 0x00A0D2D0).
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPlayer.h"
#include "engine/CInputProcessClickPastText.h"
#include "engine/CInputProcessCutScene.h"

void CPlayer::UninitModeClickPastText(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessClickPastText->RemoveFromInterface();
    InputProcessCutScene->RemoveFromInterface();
}
