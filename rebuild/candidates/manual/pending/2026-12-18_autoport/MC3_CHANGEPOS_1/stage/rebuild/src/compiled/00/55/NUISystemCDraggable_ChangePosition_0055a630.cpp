// NUISystem::CDraggable::ChangePosition(const C2DVector&, float, bool) -- move through the CHoverable base, then refresh the mouse cursor
// Leaf: ?ChangePosition@CDraggable@NUISystem@@UAEXABVC2DVector@@M_N@Z
// Retail 0x0055A630, 39 bytes, ret 0Ch; no direct callers. Identity: slot 31 of CDraggable's vtable 0x0124BA94 and CScrollBar's 0x0124B7E4
// (RTTI COL); the same slot of the Ego_r.pdb / FableWin.pdb vtables is ?ChangePosition@CDraggable@NUISystem@@UAEXABVC2DVector@@M_N@Z
// (neighbours agree). Callees: CHoverable::ChangePosition 0x0055B9F0 (qualified base call; CClickable does not override it), then
// UpdateMouseCursor (CDraggable slot 153, +0x264).
#include "engine/NUISystem_CScrollBar.h"
void NUISystem::CDraggable::ChangePosition(const C2DVector& position, float time, bool immediate)
{
    CHoverable::ChangePosition(position, time, immediate);
    UpdateMouseCursor();
}
