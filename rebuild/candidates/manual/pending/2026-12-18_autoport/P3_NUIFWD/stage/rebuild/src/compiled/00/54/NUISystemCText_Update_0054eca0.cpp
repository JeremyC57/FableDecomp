// NUISystem::CText::Update(float dt) -- the CText override: forwards to NUISystem::CChangingStateComponent::Update (0x0052C7E0), compiled as a tail call
// Leaf: ?Update@CText@NUISystem@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054ECA0, 5 bytes (`jmp rel32` to 0x0052C7E0). Virtual slot 1 of the NUISystem::CText vtable 0x01249CCC; the base body
//   0x0052C7E0 is slot 1 of the NUISystem::CChangingStateComponent vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?Update@CText@NUISystem@@UAEXM@Z; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_0052c7e0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CTEXT_LAYOUT
#include "engine/CText.h"

void NUISystem::CText::Update(float dt)
{
    NUISystem::CChangingStateComponent::Update(dt);
}
