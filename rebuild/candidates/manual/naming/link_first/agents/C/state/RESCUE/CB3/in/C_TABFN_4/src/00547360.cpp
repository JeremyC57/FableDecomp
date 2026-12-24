// NUISystem::CSwappingStateComponent::Initialise() -- the changing-state base's Initialise, then the last swap time taken from the component's time and the seed set to 13
// Leaf: ?Initialise@CSwappingStateComponent@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00547360, length 29 bytes; slot 43 of the class table 0x012485AC.
// Name: Ego_r.pdb and FableWin.pdb; members Time (+0x30), LastSwapTime (+0x168) and Seed (+0x16c) from the shared headers.
// Callee: CChangingStateComponent::Initialise @ 0x0052C730.
#define FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_MEMBERS
#define FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_VTABLE
#include "engine/NUISystem_CSwappingStateComponent.h"

void NUISystem::CSwappingStateComponent::Initialise()
{
    CChangingStateComponent::Initialise();
    LastSwapTime = Time;
    Seed = 13;
}
