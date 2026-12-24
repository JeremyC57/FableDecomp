// NUISystem::CZoomingComponent::Initialise() -- the changing-state base's Initialise, then the last input time taken from the component's time
// Leaf: ?Initialise@CZoomingComponent@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00546690, 19 bytes; slot 43 of the class table 0x01247DC4.
//   push esi ; mov esi,ecx ; call CChangingStateComponent::Initialise ; mov eax,[esi+30h] ; mov [esi+15Ch],eax ; pop esi ; ret
// Name: Ego_r.pdb and FableWin.pdb; members Time (+0x30) and LastInputTime (+0x15c) from the shared headers.
// Callee: CChangingStateComponent::Initialise @ 0x0052C730.
#define FABLE_RETAIL_CZOOMINGCOMPONENT_MEMBERS
#define FABLE_RETAIL_CZOOMINGCOMPONENT_VTABLE
#include "engine/NUISystem_CZoomingComponent.h"

void NUISystem::CZoomingComponent::Initialise()
{
    CChangingStateComponent::Initialise();
    LastInputTime = Time;
}
