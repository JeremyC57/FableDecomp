// NUISystem::CIconText::ChangeState(unsigned long state) -- the CIconText override: forwards to NUISystem::CChangingStateComponent::ChangeState (0x0052CF40), compiled as a tail call
// Leaf: ?ChangeState@CIconText@NUISystem@@UAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005419E0, 5 bytes (`jmp rel32` to 0x0052CF40). Virtual slot 48 of the NUISystem::CIconText vtable 0x012470CC; the base body
//   0x0052CF40 is slot 48 of the NUISystem::CChangingStateComponent vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?ChangeState@CIconText@NUISystem@@UAEXK@Z; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_0052cf40.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/NUISystem_CIconText.h"

void NUISystem::CIconText::ChangeState(unsigned long state)
{
    NUISystem::CChangingStateComponent::ChangeState(state);
}
