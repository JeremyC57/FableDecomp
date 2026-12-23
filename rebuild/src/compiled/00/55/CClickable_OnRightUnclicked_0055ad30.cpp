// NUISystem::CClickable::OnRightUnclicked() -- go back to the state saved at the right click, stop observing the right release
// Leaf: ?OnRightUnclicked@CClickable@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055AD30; vtable slot 149 of NUISystem::CClickable (0x0124BD2C) and of CKeyRedefiner (0x0124ADBC).
// Callees: ChangeState (primary slot 48, +0xc0), CObserver::IgnoreEvent (slot 4 of the CObserver base at +4).
// Names: Ego_r.pdb 0x005D4180 / FableWin.pdb 0x022B9CA0 ?OnRightUnclicked@CClickable@NUISystem@@UAEXXZ. On the shared engine/NUISystem_CClickable.h (kit
//   NE3_ROW_FAULTS_2), as its neighbour OnLeftUnclicked 0x0055ACF0; was a row-local class of the same name outside the namespace.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/NUISystem_CClickable.h"

namespace NUISystem {
void CClickable::OnRightUnclicked()
{
    ChangeState(StateBeforeRightClicked);
    IgnoreEvent(UI_EVENT_RIGHT_MOUSE_RELEASE);
}
}
