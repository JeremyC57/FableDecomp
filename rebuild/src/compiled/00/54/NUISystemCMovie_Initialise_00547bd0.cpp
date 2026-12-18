// NUISystem::CMovie::Initialise() -- the CMovie override: forwards to NUISystem::CChangingStateComponent::Initialise (0x0052C730), compiled as a tail call
// Leaf: ?Initialise@CMovie@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00547BD0, 5 bytes (`jmp rel32` to 0x0052C730). Virtual slot 43 of the NUISystem::CMovie vtable 0x0124881C; the base body
//   0x0052C730 is slot 43 of the NUISystem::CChangingStateComponent vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?Initialise@CMovie@NUISystem@@UAEXXZ; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_0052c730.
#define FABLE_RETAIL_CMOVIE_FORWARDS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMOVIE
#define FABLE_RETAIL_CMOVIE_MEMBERS
#include "engine/CMovie.h"

void NUISystem::CMovie::Initialise()
{
    NUISystem::CChangingStateComponent::Initialise();
}
