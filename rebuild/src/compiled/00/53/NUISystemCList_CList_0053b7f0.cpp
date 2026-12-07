// NUISystem::CList::~CList() -- leave the previously-selected list (when the def marks the list part of the list tree), stop observing
// the manager, delete the two action lists, then the members and the CChangingStateComponent base
// Leaf: ??1CList@NUISystem@@UAE@XZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053B7F0, 302 bytes; size TU (the ebp frame is VC7.1's own /Os choice, no pragma).
// Names: ??1CList@NUISystem@@UAE@XZ (Ego_r + FableWin, public virtual). Vptrs: 0x012462E4 / 0x012462BC (+4) / 0x012462B4 (+0x18), the
//   three CList vftables of engine/NUISystem_CList.h's CUIInterface / CObserver / CActionParam bases (by-hand MI check:
//   evidence/MIVT.txt). Callees: LoadAndReturnDef 0x00530EC0, std::find 0x0053C8D0 and list::erase 0x0053C7B9 on GPreviousSelected
//   0x013B8A98, CManager::GetInstance 0x0041E5F2 + RemoveObserver (slot 5) with this's CObserver base, ~_List_base<CCountedPointer<CAction> >
//   0x005357E0 + operator delete 0x00BFE9BC for PActionsOnInactive / PActionsOnSelected (+0x1AC / +0x1B0), then the implicit member
//   destructors: vector<bool> (+0x1C8, free), CCountedPointer<CAction>::ReleaseData 0x00429160 x2 (+0x1BC, +0x1B4),
//   vector<map<unsigned long, CUIState> > 0x0053CD46 (+0x17C), the two vector<CComponent*> (free), ~CChangingStateComponent 0x0052CCF0.
// Shape: the action lists are destroyed with a qualified explicit destructor call plus ::operator delete (GOTCHAS wf12 / NF423: under
//   optimize("s") a plain `delete p` calls a generated scalar deleting destructor, `push 1 ; call ??_G`; retail expands it). STLport's
//   `~list() { }` is expanded and the base destructor called; FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE declares it (no pick-any copy here:
//   the retail copy 0x005357E0 is a speed TU's). FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27 gives CListState the PDB class-key (struct,
//   Ego_r + FableWin ?SaveState@CList@NUISystem@@UAE?AUCListState@2@XZ) in the emitted vftable.
// Was: a row-local model (made-up bases CComponentRoot / CInputListener / CThirdBase, ?g_ListRegistry@@3U?$list@.., same-TU find,
//   ??1CActionList@NUISystem@@QAE@XZ, ??1CStatesVector@NUISystem@@QAE@XZ).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27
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
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT
#pragma optimize("s", on)
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "stlport/fable_algorithm.h"
namespace NUISystem {
CList::~CList()
{
    if (LoadAndReturnDef()->PartOfListTree) {
        std::list<CList*>::iterator it = std::find(GPreviousSelected.begin(), GPreviousSelected.end(), this);
        if (it != GPreviousSelected.end())
            GPreviousSelected.erase(it);
    }
    CManager::GetInstance()->RemoveObserver(this);
    typedef std::list<CCountedPointer<CAction> > CActionList;
    if (CActionList* actions = PActionsOnInactive) { actions->CActionList::~CActionList(); ::operator delete(actions); }
    if (CActionList* actions = PActionsOnSelected) { actions->CActionList::~CActionList(); ::operator delete(actions); }
}
}
