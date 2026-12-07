// NUISystem::CList::Die() -- leave the previously-selected list (when the def marks the list part of the list tree), unregister every
// scrolling child from the manager and tell it, then the component's Die
// Leaf: ?Die@CList@NUISystem@@UAEXXZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00536A30, 242 bytes; size TU (the ebp frame is VC7.1's own /Os choice, no pragma).
// Names: ?Die@CList@NUISystem@@UAEXXZ (Ego_r + FableWin). Callees: CComponent::LoadAndReturnDef (slot 108) 0x00530EC0, CUIDef::PartOfListTree
//   (+0x20A, engine/NUISystem_CUIDef.h, as the landed ~CList), std::find 0x0053C8D0 and list::erase 0x0053C7B9 on the protected static
//   GPreviousSelected 0x013B8A98 (both PDBs: Ego_r names its dynamic initializer, FableWin its public fastcall getter and the
//   list<NUISystem::CList*> type), CManager::GetInstance 0x0041E5F2 + CObservable::RemoveObserver (slot 5) with each child's CObserver
//   base (+4, null-checked), CComponent::OnObserverRemove (slot 109, retail slot target 0x0052F200 = ?OnObserverRemove@CComponent@NUISystem@@UAEXXZ,
//   Ego_r + FableWin), and CComponent::Die 0x00530720.
// Was: a row-local model over the made-up ?g_ListRegistry@@3U?$list@PAVCList@NUISystem@@@@A, a same-TU non-template find
//   (?find@@YI..) and list erase (?erase@?$list@PAVCList@NUISystem@@@@..); now the shared headers and the STLport list / find.
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT
#pragma optimize("s", on)
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "stlport/fable_algorithm.h"
namespace NUISystem {
void CList::Die()
{
    if (LoadAndReturnDef()->PartOfListTree) {
        std::list<CList*>::iterator it = std::find(GPreviousSelected.begin(), GPreviousSelected.end(), this);
        if (it != GPreviousSelected.end())
            GPreviousSelected.erase(it);
    }
    for (unsigned long i = 0; i < ScrollingChildren.size(); ++i) {
        CManager::GetInstance()->RemoveObserver(ScrollingChildren[i]);
        ScrollingChildren[i]->OnObserverRemove();
    }
    CComponent::Die();
}
}
