// NUISystem::CList::ScrollToLastChild() -- recompute the visibility, then move the list by the rows hidden after the selection
// Leaf: ?ScrollToLastChild@CList@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053633E, 172 bytes; CList TU (size-optimised; the ebp frame is VC7.1's own /Os choice).
//   Slot 179 of ??_7CList@NUISystem@@6BCUIInterface@1@@ (0x012462E4; landing def27_lr evidence/MIVT.txt).
// Names: Ego_r + FableWin name sets (public virtual; HEAD spelt it QAE). Was a row-local model (method-pointer vtable reads); now
//   engine/NUISystem_CList.h: ComputeChildrenVisibility (slot 185, 0x005379F5) and ChangeTargetPositionDelta (CComponent slot 33,
//   0x0052EAF0) as virtual calls; ScrollingChildrenVisibility is the retail byte vector<bool> (+0x1C8, FABLE_RETAIL_CLIST); the
//   unsigned count converts through the 2^32 fixup; -25.0f from the float pool 0x012462A4.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
namespace NUISystem {
void CList::ScrollToLastChild()
{
    if (!ScrollingChildren.empty()) {
        ComputeChildrenVisibility();
        unsigned long visible = 0, hiddenBefore = 0;
        for (unsigned long i = 0; i < ScrollingChildrenVisibility.size(); ++i) {
            if (ScrollingChildrenVisibility[i])
                ++visible;
            else if (i < (unsigned long)SelectedChild)
                ++hiddenBefore;
        }
        C2DVector delta(0.0f, (float)(ScrollingChildrenVisibility.size() - hiddenBefore - visible) * -25.0f);
        ChangeTargetPositionDelta(delta, 0.0f, false);
    }
}
}
