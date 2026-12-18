// NUISystem::CIconText::Update(float dt) -- the CIconText override: forwards to NUISystem::CChangingStateComponent::Update (0x0052C7E0), compiled as a tail call
// Leaf: ?Update@CIconText@NUISystem@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005419D0, 5 bytes (`jmp rel32` to 0x0052C7E0). Virtual slot 1 of the NUISystem::CIconText vtable 0x012470CC; the base body
//   0x0052C7E0 is slot 1 of the NUISystem::CChangingStateComponent vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?Update@CIconText@NUISystem@@UAEXM@Z; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_0052c7e0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/NUISystem_CIconText.h"

void NUISystem::CIconText::Update(float dt)
{
    NUISystem::CChangingStateComponent::Update(dt);
}
