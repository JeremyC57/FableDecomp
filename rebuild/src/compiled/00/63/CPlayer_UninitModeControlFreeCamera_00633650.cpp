// CPlayer::UninitModeControlFreeCamera(EPlayerMode mode, CProcessedInput* input) -- detaches the ControlFreeCamera input process from the player interface
// Leaf: ?UninitModeControlFreeCamera@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00633650, 21 bytes: `mov byte ptr [ecx+223h],0 ; mov ecx,[ecx+14Ch] ; call CAInputProcess::RemoveFromInterface 0x00A0D2D0 ; ret 8`.
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeControlFreeCamera@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z (private); the landed PlayerModeInfo initialiser 0x0121AF20 binds this spelling
//   (rebuild/oracles/reloc_bindings.tsv). Member: engine/CPlayer.h InputProcessControlFreeCamera (+0x14C, boost::scoped_ptr<CInputProcessControlFreeCamera>).
// ControllingFreeCamera (+0x223, engine/CPlayer.h) is cleared first: the landed InitModeControlFreeCamera 0x006335E0 sets it.
// Shape: the landed CPlayer::UninitModeFishing 0x00633780 (one RemoveFromInterface on the member's scoped_ptr); both hook arguments unused (`ret 8`).
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPlayer.h"
#include "engine/CInputProcessControlFreeCamera.h"

void CPlayer::UninitModeControlFreeCamera(EPlayerMode mode, CProcessedInput* input)
{
    ControllingFreeCamera = false;
    InputProcessControlFreeCamera->RemoveFromInterface();
}