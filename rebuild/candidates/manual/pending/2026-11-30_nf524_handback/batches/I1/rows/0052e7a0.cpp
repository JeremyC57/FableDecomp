// NUISystem::CComponent::SetColour -- snap the colour: target, initial and current colour all take the argument
// Leaf: ?SetColour@CComponent@NUISystem@@UAEXABVCRGBColour@@@Z
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE, R520-2 port_onto_header): defined on the real class of engine/NUISystem_CComponent.h
//   (slot 13, the Ego_r.pdb / FableWin.pdb spelling), in the form of the landed 0x0052E9B0 SetRenderColour. Was ?SetColour@CComponent@NUISystem@@QAEXABVCRGBColour@@@Z (a local pad
//   model of CComponent with the same member offsets).
#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
void CComponent::SetColour(const CRGBColour& colour)
{
    CRGBColour value;
    value = colour;
    TargetColour = value;
    InitialColour = value;
    Colour = value;
}
}
