// NUISystem::CSwappingStateComponent::Initialise() -- the CChangingStateComponent initialiser, then LastSwapTime starts from the component's Time and Seed from 13
// Leaf: ?Initialise@CSwappingStateComponent@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00547360, length 29 bytes.
// Identity: slot 43 of the NUISystem::CSwappingStateComponent vtable 0x012485AC, and in no other table; Ego_r.pdb / FableWin.pdb
//   ?Initialise@CSwappingStateComponent@NUISystem@@UAEXXZ.
// Callee: NUISystem::CChangingStateComponent::Initialise() 0x0052C730.
// Shape: `push esi ; mov esi,ecx` keeps `this` for the two stores after the base call; Time (+0x30) is read after the call, the 13 is an immediate store.
#define FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_MEMBERS
#define FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_OVERRIDES
#include "engine/NUISystem_CSwappingStateComponent.h"
namespace NUISystem {
void CSwappingStateComponent::Initialise()
{
    CChangingStateComponent::Initialise();
    LastSwapTime = Time;
    Seed = 13;
}
}
