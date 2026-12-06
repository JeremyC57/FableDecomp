// NUISystem::CDraggable::ChangePosition(const C2DVector&, float, bool) -- move through the CComponent base, then refresh the hover state
// Leaf: ?ChangePosition@CDraggable@NUISystem@@UAEXABVC2DVector@@M_N@Z
// Retail 0x0055B9F0, 39 bytes, ret 0Ch. Callees: NUISystem::CComponent::ChangePosition 0x0052E9C0 (a qualified base call that skips
// CHoverable's override; Ego_r + FableWin ?ChangePosition@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z), then UpdateHovering (CHoverable
// slot 145, +0x244). CDraggable overrides ChangePosition (Ego_r + FableWin ?ChangePosition@CDraggable@NUISystem@@UAEXABVC2DVector@@M_N@Z).
// PRIORITY def20 (DEF19): was a row-local CComponent / CDraggable model (non-virtual QAE self; the base spelt QAE through the
// reloc_bindings binder line ?ChangePosition@CComponent@NUISystem@@QAEXABVC2DVector@@M_N@Z -> 0x0052E9C0); now the shared
// engine/NUISystem_CScrollBar.h (CDraggable : CClickable : CHoverable, engine/NUISystem_CClickable.h).
#include "engine/NUISystem_CScrollBar.h"
void NUISystem::CDraggable::ChangePosition(const C2DVector& position, float time, bool immediate)
{
    CComponent::ChangePosition(position, time, immediate);
    UpdateHovering();
}
