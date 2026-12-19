// NUISystem::CHoverable::ChangePosition(const C2DVector&, float, bool) -- move through the CComponent base, then refresh the hover state
// Leaf: ?ChangePosition@CHoverable@NUISystem@@UAEXABVC2DVector@@M_N@Z
// Retail 0x0055B9F0, 39 bytes, ret 0Ch. Callees: NUISystem::CComponent::ChangePosition 0x0052E9C0 (Ego_r + FableWin
// ?ChangePosition@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z), then UpdateHovering (CHoverable slot 145, +0x244).
// Identity (MC3_CHANGEPOS_1): slot 31 of every CHoverable-derived vtable that does not override it (CMenuEntry 0x0124662C, CFrontEndButton
// 0x01249554, CKeyRedefiner 0x0124ADBC, CNavButton 0x0124B04C, CClickable 0x0124BD2C, CHoverable 0x0124BFB4); the same slot of those classes'
// Ego_r.pdb / FableWin.pdb vtables is ?ChangePosition@CHoverable@NUISystem@@UAEXABVC2DVector@@M_N@Z. CDraggable's own vtable 0x0124BA94 slot 31
// is 0x0055A630 (CDraggable::ChangePosition, which calls this). Was landed as ?ChangePosition@CDraggable@NUISystem@@ (same bytes).
#include "engine/NUISystem_CClickable.h"
void NUISystem::CHoverable::ChangePosition(const C2DVector& position, float time, bool immediate)
{
    CComponent::ChangePosition(position, time, immediate);
    UpdateHovering();
}
