// NUISystem::CList::RestoreState(CListState&) -- replay a saved menu path with the front end in restoring mode: select each saved child
//   of the current list, change it to UI_STATE_LIST_ACTIVE and pump updates until the change is done, run a menu entry's actions, and
//   descend into the child's list
// Leaf: ?RestoreState@CList@NUISystem@@UAEXAAUCListState@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00536C64, 373 bytes, `ret 4`; size-optimised TU. Slot 160 of ??_7CList@NUISystem@@6BCUIInterface@1@@.
// Callees: CManager::GetInstance 0x0041E5F2 (SetRestoring inline: +0xA4); virtual slots through the shared headers: the list's 158
//   SetDefaultChild(long), 48 ChangeState, 49 ChangedState, 163 GetScrollingChildren; this->Update (slot 1, 5.0f @ 0x012462A8 and
//   1.0f x10); the child's 65 GetType, 53 GetChildren; the UI_TYPE_MENU_ENTRY (7) child's CMenuEntry::GetActions (154) and
//   CComponent::ExecuteActions (131); a UI_TYPE_LIST (8) grandchild becomes the current list.
// Names: Ego_r + FableWin name sets (?RestoreState@CList@NUISystem@@UAEXAAUCListState@2@@Z; CListState is a struct: Ego_r TPI). Was
//   ?RestoreState@CList@NUISystem@@QAEXABULongList@2@@Z (a row-local CComponent / CList / LongList model); now a port onto
//   engine/NUISystem_CList.h, NUISystem_CListState.h, NUISystem_CMenuEntry.h (+FABLE_RETAIL_CMENUENTRY_GETACTIONS, Ego_r + FableWin) and
//   NUISystem_CManager.h (+FABLE_RETAIL_CMANAGER_SETRESTORING, FableWin.pdb only: one PDB set).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27
#define FABLE_RETAIL_CMANAGER_SETRESTORING
#define FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#define FABLE_RETAIL_CMENUENTRY_ACTIONLISTS
#define FABLE_RETAIL_CMENUENTRY_GETACTIONS
#pragma optimize("s", on)
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CListState.h"
#include "engine/NUISystem_CMenuEntry.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
void CList::RestoreState(CListState& state)
{
    CManager* manager = CManager::GetInstance();
    manager->SetRestoring(true);
    CList* list = this;
    for (std::list<std::pair<long, long> >::iterator it = state.Structure.begin(); it != state.Structure.end(); ++it) {
        long index = it->first;
        list->SetDefaultChild(index);
        list->ChangeState(UI_STATE_LIST_ACTIVE);
        while (!list->ChangedState())
            Update(5.0f);
        for (long frame = 10; frame; --frame)
            Update(1.0f);
        if (list->GetScrollingChildren()[index]->GetType() == UI_TYPE_MENU_ENTRY) {
            CMenuEntry* entry = static_cast<CMenuEntry*>(list->GetScrollingChildren()[index]);
            entry->ExecuteActions(entry->GetActions());
        }
        CComponent* child = list->ScrollingChildren[index];
        unsigned long i = 0;
        for (; i != child->GetChildren().size(); ++i) {
            CComponent* grandchild = child->GetChildren()[i].Data;
            if (grandchild->GetType() == UI_TYPE_LIST) {
                list = static_cast<CList*>(grandchild);
                break;
            }
        }
        if (i == child->GetChildren().size())
            break;
    }
    manager->SetRestoring(false);
}
}
