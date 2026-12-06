// NUISystem::CComponent::ChangeZoomDelta(const C2DVector&, float, bool) -- ChangeZoom to the current zoom plus a delta
// Leaf: ?ChangeZoomDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z
// Retail 0x0052EC20, 55 bytes, ret 0Ch. CComponent vftable slot 36 (Ego_r + FableWin). Calls ChangeZoom (slot 35, +0x8C) with the summed
// vector built in the 8-byte frame; time and the bool are passed through as stack dwords.
// PRIORITY def20 (DEF19): was a row-local model (`CComponent_Retail::ChangeZoomDelta(const C2DVector&, long, long)`);
//   now the shared engine/NUISystem_CComponent.h.
#include "engine/NUISystem_CComponent.h"
void NUISystem::CComponent::ChangeZoomDelta(const C2DVector& delta, float time, bool immediate)
{
    ChangeZoom(C2DVector(Zoom.X + delta.X, Zoom.Y + delta.Y), time, immediate);
}
