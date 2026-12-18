// NUISystem::CIconText::Initialise() -- the CIconText override: forwards to NUISystem::CChangingStateComponent::Initialise (0x0052C730), compiled as a tail call
// Leaf: ?Initialise@CIconText@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005419C0, 5 bytes (`jmp rel32` to 0x0052C730). Virtual slot 43 of the NUISystem::CIconText vtable 0x012470CC; the base body
//   0x0052C730 is slot 43 of the NUISystem::CChangingStateComponent vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?Initialise@CIconText@NUISystem@@UAEXXZ; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_0052c730.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/NUISystem_CIconText.h"

void NUISystem::CIconText::Initialise()
{
    NUISystem::CChangingStateComponent::Initialise();
}
