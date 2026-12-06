// CPlayer::UninitModeRebootGame(EPlayerMode mode, CProcessedInput* input) -- detaches the RebootGame input process from the player interface
// Leaf: ?UninitModeRebootGame@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006336B0, 14 bytes: `mov ecx,[ecx+178h] ; call CAInputProcess::RemoveFromInterface 0x00A0D2D0 ; ret 8`.
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeRebootGame@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z (private); the landed PlayerModeInfo initialiser 0x0121AF20 binds this spelling
//   (rebuild/oracles/reloc_bindings.tsv). Member: engine/CPlayer.h InputProcessRebootGame (+0x178, boost::scoped_ptr<CInputProcessRebootGame>).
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
#include "engine/CInputProcessRebootGame.h"

void CPlayer::UninitModeRebootGame(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessRebootGame->RemoveFromInterface();
}