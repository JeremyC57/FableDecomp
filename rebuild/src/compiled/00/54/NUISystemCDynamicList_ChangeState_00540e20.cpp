// NUISystem::CDynamicList::ChangeState(unsigned long state) -- the CDynamicList override: forwards to NUISystem::CChangingStateComponent::ChangeState (0x0052CF40), compiled as a tail call
// Leaf: ?ChangeState@CDynamicList@NUISystem@@UAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00540E20, 5 bytes (`jmp rel32` to 0x0052CF40). Virtual slot 48 of the NUISystem::CDynamicList vtable 0x01246E44; the base body
//   0x0052CF40 is slot 48 of the NUISystem::CChangingStateComponent vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?ChangeState@CDynamicList@NUISystem@@UAEXK@Z; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_0052cf40.
#define FABLE_RETAIL_CDYNAMICLIST_FORWARDS
#define FABLE_RETAIL_CDYNAMICLIST_VSLOTS
#define FABLE_RETAIL_CDYNAMICLIST_MEMBERS
#include "engine/NUISystem_CDynamicList.h"

void NUISystem::CDynamicList::ChangeState(unsigned long state)
{
    NUISystem::CChangingStateComponent::ChangeState(state);
}
