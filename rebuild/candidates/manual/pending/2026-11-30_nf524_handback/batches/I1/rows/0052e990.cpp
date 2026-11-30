// NUISystem::CComponent::SetRenderZoom -- store the zoom used for rendering
// Leaf: ?SetRenderZoom@CComponent@NUISystem@@UAEXAAVC2DVector@@@Z
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE, R520-2 port_onto_header): defined on the real class of engine/NUISystem_CComponent.h
//   (slot 29, the Ego_r.pdb / FableWin.pdb spelling), in the form of the landed 0x0052E9B0 SetRenderColour. Was ?SetRenderZoom@CComponent@NUISystem@@QAEXAAVC2DVector@@@Z (a local pad
//   model of CComponent with the same member offsets).
#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
void CComponent::SetRenderZoom(C2DVector& zoom)
{
    RenderZoom = zoom;
}
}
