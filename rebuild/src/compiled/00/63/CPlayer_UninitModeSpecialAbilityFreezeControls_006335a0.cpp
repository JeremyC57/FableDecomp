// CPlayer::UninitModeSpecialAbilityFreezeControls(EPlayerMode mode, CProcessedInput* input) -- detaches the FreezeControls input process from the player interface
// Leaf: ?UninitModeSpecialAbilityFreezeControls@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006335A0, 14 bytes: `mov ecx,[ecx+148h] ; call CAInputProcess::RemoveFromInterface 0x00A0D2D0 ; ret 8`.
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeSpecialAbilityFreezeControls@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z (private); the landed PlayerModeInfo initialiser 0x0121AF20 binds this spelling
//   (rebuild/oracles/reloc_bindings.tsv). Member: engine/CPlayer.h InputProcessFreezeControls (+0x148, boost::scoped_ptr<CInputProcessFreezeControls>).
// Byte-identical to UninitModeFreezeControls 0x00633590 (the same process member +0x148); each address is its own PlayerModeInfo entry,
//   bound by name in 0x0121AF20.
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
#include "engine/CInputProcessFreezeControls.h"

void CPlayer::UninitModeSpecialAbilityFreezeControls(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessFreezeControls->RemoveFromInterface();
}