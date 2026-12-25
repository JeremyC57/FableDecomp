// NUISystem::CClickable::OnUnhovered() -- CHoverable::OnUnhovered(), then stop observing the four mouse button events
// Leaf: ?OnUnhovered@CClickable@NUISystem@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055AEF0, 50 bytes. Slot 144 of CClickable's first class table 0x0124BD2C (RTTI .?AVCClickable@NUISystem@@), which every
//   derived table without an override holds too; name in Ego_r.pdb and FableWin.pdb. The mirror of OnHovered 0x0055AEB0.
// Callees: CHoverable::OnUnhovered 0x0055B9A0 (called qualified), then IgnoreEvent, slot 4 of the CObserver table at +4, for events 26, 31, 27 and 32.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/NUISystem_CClickable.h"

namespace NUISystem {
void CClickable::OnUnhovered()
{
    CHoverable::OnUnhovered();
    IgnoreEvent(UI_EVENT_LEFT_MOUSE_CLICK);
    IgnoreEvent(UI_EVENT_LEFT_MOUSE_HELD);
    IgnoreEvent(UI_EVENT_RIGHT_MOUSE_CLICK);
    IgnoreEvent(UI_EVENT_RIGHT_MOUSE_HELD);
}
}
