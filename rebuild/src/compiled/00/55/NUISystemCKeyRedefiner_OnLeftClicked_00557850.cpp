// NUISystem::CKeyRedefiner::OnLeftClicked() -- the CKeyRedefiner override: forwards to NUISystem::CClickable::OnLeftClicked (0x0055AF60), compiled as a tail call
// Leaf: ?OnLeftClicked@CKeyRedefiner@NUISystem@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00557850, 5 bytes (`jmp rel32` to 0x0055AF60). Virtual slot 146 of the NUISystem::CKeyRedefiner vtable 0x0124ADBC;
//   the base body 0x0055AF60 is slot 146 of the NUISystem::CClickable vtable 0x0124BD2C.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?OnLeftClicked@CKeyRedefiner@NUISystem@@MAEXXZ (protected virtual); the callee binds the base member's
//   PDB spelling. Was a free extern "C" forwarder `Forward` (a shared stand-in name) to the placeholder ForwardTarget_0055af60.
#define FABLE_RETAIL_CKEYREDEFINER_FORWARDS
#include "engine/NUISystem_CKeyRedefiner.h"

void NUISystem::CKeyRedefiner::OnLeftClicked()
{
    NUISystem::CClickable::OnLeftClicked();
}
