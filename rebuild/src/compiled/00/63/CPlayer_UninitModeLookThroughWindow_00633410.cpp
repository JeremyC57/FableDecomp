// CPlayer::UninitModeLookThroughWindow(EPlayerMode, CProcessedInput*) -- leaving the look-through-window mode: nothing to undo
// Leaf: ?UninitModeLookThroughWindow@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe @ 0x00633410, 3 bytes (`ret 8`, thiscall, both hook arguments unused).
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeLookThroughWindow@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z (private); the landed
//   PlayerModeInfo initialiser 0x0121AF20 binds this spelling (reloc_bindings.tsv).
// Model: engine/CPlayer.h FABLE_RETAIL_PLAYER (the private declaration), as the landed UninitModeBoastUI 0x00633880.
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPlayer.h"

void CPlayer::UninitModeLookThroughWindow(EPlayerMode mode, CProcessedInput* input)
{
}