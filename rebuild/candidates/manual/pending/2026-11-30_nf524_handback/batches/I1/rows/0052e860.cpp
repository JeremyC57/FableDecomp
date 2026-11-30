// NUISystem::CComponent::SetPosition -- snap the position: target, initial and current position all take the argument
// Leaf: ?SetPosition@CComponent@NUISystem@@UAEXABVC2DVector@@@Z
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE, R520-2 port_onto_header): defined on the real class of engine/NUISystem_CComponent.h
//   (slot 15, the Ego_r.pdb / FableWin.pdb spelling), in the form of the landed 0x0052E9B0 SetRenderColour. Was ?SetPosition@CComponent@NUISystem@@QAEXABVC2DVector@@@Z (a local pad
//   model of CComponent with the same member offsets).
#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
void CComponent::SetPosition(const C2DVector& position)
{
    TargetPosition = position;
    InitialPosition = position;
    Position = position;
}
}
