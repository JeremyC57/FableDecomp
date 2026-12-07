// NUISystem::CList::ExecuteActions(std::list<CCountedPointer<CAction> >*) -- hand every action of the list to the UI manager
// Leaf: ?ExecuteActions@CList@NUISystem@@MAEXPAV?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00536B22, 45 bytes; CList TU (size-optimised). Slot 131 of ??_7CList@NUISystem@@6BCUIInterface@1@@
//   (0x012462E4; landing def27_lr evidence/MIVT.txt); CList-derived vftables 0x012464F0 / 0x01249430 inherit it.
// Names: Ego_r + FableWin name sets (protected virtual). Was: ?ExecuteActions@CComponent@@QAEXPAU?$CRetailList@UCCountedActionPointer@@@@@Z
//   (a row-local model); now the shared headers engine/NUISystem_CList.h + NUISystem_CManager.h. Callees: CManager::GetInstance
//   0x0041E5F2 and CManager slot 14 (+0x38) Action(CCountedPointer<CAction>&) with each node's value; end() re-read every pass.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_CMANAGER
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
void CList::ExecuteActions(std::list<CCountedPointer<CAction> >* actions)
{
    if (actions) {
        for (std::list<CCountedPointer<CAction> >::iterator it = actions->begin(); it != actions->end(); ++it)
            CManager::GetInstance()->Action(*it);
    }
}
}
