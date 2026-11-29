// Empty member hook. __fastcall this=ecx.
// Leaf: ?InitModeLookThroughWindow@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `T` replaced by the shared header
//   engine/CPlayer.h (declaration line 344, opt-in FABLE_RETAIL_PLAYER); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?Hook@T@@QAEXHH@Z. Fields by offset: none.
#define FABLE_RETAIL_PLAYER
#include "engine/CPlayer.h"
void CPlayer::InitModeLookThroughWindow(EPlayerMode a0, CProcessedInput * a1)
{}