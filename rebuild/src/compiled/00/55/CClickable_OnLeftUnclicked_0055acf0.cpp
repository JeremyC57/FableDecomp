// NUISystem::CClickable::OnLeftUnclicked() -- restore the state saved at left-click, stop observing the left-release event, run the on-left-unclicked actions
// Leaf: ?OnLeftUnclicked@CClickable@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055ACF0, length 50 bytes; vtable slot 147 of NUISystem::CClickable (0x0124BD2C).
// Callees: ChangeState(unsigned long) (primary slot 48, +0xc0, CChangingStateComponent::ChangeState 0x0052CF40), CObserver::IgnoreEvent
//   (slot 4 on the +4 CObserver subobject; the row's old model called it StopObservingEvent), CComponent::ExecuteActions (primary slot 131, +0x20c, 0x005309B0).
// Names (PLAN6 producer P3, kit P3_CLK_1): Ego_r.pdb + FableWin.pdb ?OnLeftUnclicked@CClickable@NUISystem@@UAEXXZ. Ported onto engine/NUISystem_CClickable.h
//   (the real class on CHoverable / CChangingStateComponent / CComponent); was the row-local model's ?OnLeftUnclicked@CClickable_Retail@@QAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/NUISystem_CClickable.h"

namespace NUISystem {
void CClickable::OnLeftUnclicked()
{
    ChangeState(StateBeforeLeftClicked);
    IgnoreEvent(UI_EVENT_LEFT_MOUSE_RELEASE);
    ExecuteActions(PActionsOnLeftUnclicked);
}
}
