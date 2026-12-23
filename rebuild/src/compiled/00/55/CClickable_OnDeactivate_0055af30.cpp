// NUISystem::CClickable::OnDeactivate() -- CHoverable::OnDeactivate(), clear the left and right click flags, stop observing the two release events
// Leaf: ?OnDeactivate@CClickable@NUISystem@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055AF30, length 46 bytes; vtable slot 141 of NUISystem::CClickable (0x0124BD2C) and of CKeyRedefiner
//   (0x0124ADBC).
// Callees: CHoverable::OnDeactivate 0x0055BDE0 (direct base call), CObserver::IgnoreEvent (slot 4 of the CObserver base at +4). The two flags share one
//   `xor al,al`.
// Names: Ego_r.pdb 0x005D4370 / FableWin.pdb 0x022BA360 ?OnDeactivate@CClickable@NUISystem@@MAEXXZ. On the shared engine/NUISystem_CClickable.h (kit
//   NE3_ROW_FAULTS_2); was the row-local model's ?OnDeactivate@CClickable_Retail@@QAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/NUISystem_CClickable.h"

namespace NUISystem {
void CClickable::OnDeactivate()
{
    CHoverable::OnDeactivate();
    WasLeftClicked = false;
    WasRightClicked = false;
    IgnoreEvent(UI_EVENT_LEFT_MOUSE_RELEASE);
    IgnoreEvent(UI_EVENT_RIGHT_MOUSE_RELEASE);
}
}
