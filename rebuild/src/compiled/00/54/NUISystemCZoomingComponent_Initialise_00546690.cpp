// NUISystem::CZoomingComponent::Initialise() -- the CChangingStateComponent initialiser, then LastInputTime starts from the component's Time
// Leaf: ?Initialise@CZoomingComponent@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00546690, 19 bytes:
//   push esi ; mov esi,ecx ; call CChangingStateComponent::Initialise ; mov eax,[esi+30h] ; mov [esi+15Ch],eax ; pop esi ; ret
// Identity: slot 43 of the NUISystem::CZoomingComponent vtable 0x01247DC4, and in no other table; Ego_r.pdb / FableWin.pdb
//   ?Initialise@CZoomingComponent@NUISystem@@UAEXXZ.
// Callee: NUISystem::CChangingStateComponent::Initialise() 0x0052C730.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CZOOMINGCOMPONENT_MEMBERS
#define FABLE_RETAIL_CZOOMINGCOMPONENT_OVERRIDES
#include "engine/NUISystem_CZoomingComponent.h"
namespace NUISystem {
void CZoomingComponent::Initialise()
{
    CChangingStateComponent::Initialise();
    LastInputTime = Time;
}
}
