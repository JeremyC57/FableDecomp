// NUISystem::CText::Initialise() -- the CText override: forwards to NUISystem::CChangingStateComponent::Initialise (0x0052C730), compiled as a tail call
// Leaf: ?Initialise@CText@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054EC90, 5 bytes (`jmp rel32` to 0x0052C730). Virtual slot 43 of the NUISystem::CText vtable 0x01249CCC; the base body
//   0x0052C730 is slot 43 of the NUISystem::CChangingStateComponent vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?Initialise@CText@NUISystem@@UAEXXZ; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_0052c730.
#define FABLE_RETAIL_CTEXT_FORWARDS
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

void NUISystem::CText::Initialise()
{
    NUISystem::CChangingStateComponent::Initialise();
}
