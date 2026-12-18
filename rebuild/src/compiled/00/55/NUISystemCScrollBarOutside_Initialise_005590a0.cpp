// NUISystem::CScrollBarOutside::Initialise() -- the CScrollBarOutside override: forwards to NUISystem::CClickable::Initialise (0x0055AC90), compiled as a tail call
// Leaf: ?Initialise@CScrollBarOutside@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005590A0, 5 bytes (`jmp rel32` to 0x0055AC90). Virtual slot 43 of the NUISystem::CScrollBarOutside vtable 0x0124B54C; the base body
//   0x0055AC90 is slot 43 of the NUISystem::CClickable vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?Initialise@CScrollBarOutside@NUISystem@@UAEXXZ; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_0055ac90.
#define FABLE_RETAIL_CSCROLLBAROUTSIDE_FORWARDS
#include "engine/NUISystem_CScrollBarOutside.h"

void NUISystem::CScrollBarOutside::Initialise()
{
    NUISystem::CClickable::Initialise();
}
