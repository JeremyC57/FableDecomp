// NUISystem::CList::AreThereAnyDeletions() -- true when any scrolling child's deletion method is set
// Leaf: ?AreThereAnyDeletions@CList@NUISystem@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005362F2, 76 bytes; CList TU (size-optimised). Slot 169 of ??_7CList@NUISystem@@6BCUIInterface@1@@
//   (0x012462E4; landing def27_lr evidence/MIVT.txt).
// Names: Ego_r + FableWin name sets (public virtual; HEAD spelt it QAE). Was a row-local model; now engine/NUISystem_CList.h +
//   NUISystem_CDeletion.h. Callee: CComponent slot 63 (+0xFC) GetDeletion, its Method (+0) tested against UI_DO_NOT_DELETE.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CDeletion.h"
namespace NUISystem {
bool CList::AreThereAnyDeletions()
{
    for (unsigned long i = 0; i != ScrollingChildren.size(); ++i) {
        if (ScrollingChildren[i]->GetDeletion().Method != CDeletion::UI_DO_NOT_DELETE)
            return true;
    }
    return false;
}
}
