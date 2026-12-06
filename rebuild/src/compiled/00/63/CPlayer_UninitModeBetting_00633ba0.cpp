// CPlayer::UninitModeBetting(EPlayerMode mode, CProcessedInput* input) -- detaches the Betting input process from the player interface
// Leaf: ?UninitModeBetting@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00633BA0, 14 bytes: `mov ecx,[ecx+1E0h] ; call CAInputProcess::RemoveFromInterface 0x00A0D2D0 ; ret 8`.
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeBetting@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z (private); the landed PlayerModeInfo initialiser 0x0121AF20 binds this spelling
//   (rebuild/oracles/reloc_bindings.tsv). Member: engine/CPlayer.h InputProcessBetting (+0x1E0, boost::scoped_ptr<CInputProcessBetting>).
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
#include "engine/CInputProcessBetting.h"

void CPlayer::UninitModeBetting(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessBetting->RemoveFromInterface();
}