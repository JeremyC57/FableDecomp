// NUISystem::CScrollableList::ProcessEvent(EEvent event) -- list input: run the component handler, then scroll the visible window up
//   (SPELL_LIST_UP / MOUSE_WHEEL_UP: TopOfList - 1 while above 0) or down (SPELL_LIST_DOWN / MOUSE_WHEEL_DOWN: TopOfList + 1 while
//   more children than VisibleListItems lie below it), re-laying the visible items (UpdateVisibleList(0.2, 0.2)); on SELECT with the
//   main game component up and the redefiner able to accept changes: pop the previous-selected list when it holds more than one list
//   (6 to the popped front, 3 to the new front, the list stops observing), play the forward sound, set the manager's change (accept),
//   and save the user profile
// Leaf: ?ProcessEvent@CScrollableList@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00555CF0, 384 bytes incl. the 4-entry jump table + 34-byte index table, `ret 4`.
// Identity: CScrollableList's CObserver vtable 0x0124A708 slot 1 (CObserver::ProcessEvent override; `this` is the CObserver subobject,
//   full object - 4, so members read at retail offset - 4); Ego_r.pdb + FableWin.pdb ?ProcessEvent@CScrollableList@NUISystem@@UAEXW4EEvent@2@@Z.
//   Events (engine/NUISystem_enums.h): SELECT 4, SPELL_LIST_UP 16 / SPELL_LIST_DOWN 17, MOUSE_WHEEL_UP 36 / MOUSE_WHEEL_DOWN 37 (index
//   bytes: 0 -> SELECT 0x00555D87, 12 / 32 -> up 0x00555D18, 13 / 33 -> down 0x00555D29, 3 -> default 0x00555E6C).
// Callees: CComponent::ProcessEvent 0x0052E830 (direct), CScrollableList::UpdateVisibleList 0x00555A90 (Ego_r protected), the protected
//   static CMainGameComponent::PMainGameComponent 0x013B86A0 (null test, inline Get()), CRedefinerList::CanAcceptChanges 0x00556540,
//   CList::GPreviousSelected 0x013B8A98 (list<CList*>) size() 0x0042B707 / pop_front() 0x0053C7D9 and the front list's ChangeState
//   (slot 48), CManager::GetInstance 0x0041E5F2 and its virtuals RemoveObserver (slot 5), PlaySoundW (40), GetMiscThingsDef (42;
//   CDefPointer<CUIMiscThingsDef> by hidden pointer, SoundForward +0x1A0), SetChange (32), CUserProfileManager::Get 0x0040D2A0 and
//   Save 0x0040A740.
// Layout: engine/NUISystem_CScrollableList.h (TopOfList +0x15C, VisibleListItems +0x160) over CComponent's Children vector +0xB0
//   (CCountedPointer<CComponent>, 8 bytes: `sar 3`).
// Shape: the cases in source order up, down, SELECT (the up / down blocks share the UpdateVisibleList tail); the children size() is
//   re-read in the down test.
// PRIORITY def25 (DEF25, BRIEF_DEF25 scope 2): was a row-local model (Component / Observer / CManager slot structs, the made-up base
//   ?ProcessEvent@Observer@NUISystem@@UAEXH@Z, the made-up ?GetUserProfileManager@NUISystem@@YIPAUCUserProfileManager@1@XZ and the
//   wrong-namespace ?Save@CUserProfileManager@NUISystem@@QAEXXZ; self `UAEXH`); now the shared headers, so the self is the PDB EEvent
//   spelling and every callee binds its landed spelling.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT   // NUISystem::CList::GPreviousSelected 0x013B8A98 is the protected static (Ego_d 1V), as landed 0x00549440
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CSCROLLABLELIST_VISIBLELIST
#define FABLE_RETAIL_CSCROLLABLELIST_PROCESSEVENT
#define FABLE_RETAIL_CREDEFINERLIST_CANACCEPTCHANGES
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETTERS
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CScrollableList.h"
#include "engine/NUISystem_CRedefinerList.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CUserProfileManager.h"
namespace std {   // declared only: retail calls both out of line
template<> unsigned int list<NUISystem::CList*>::size() const;   // 0x0042B707
template<> void list<NUISystem::CList*>::pop_front();            // 0x0053C7D9
}
namespace NUISystem {
void CScrollableList::ProcessEvent(EEvent event)
{
    CComponent::ProcessEvent(event);
    switch (event) {
    case UI_EVENT_SPELL_LIST_UP:
    case UI_EVENT_MOUSE_WHEEL_UP:
        if (TopOfList > 0) {
            --TopOfList;
            UpdateVisibleList(0.2f, 0.2f);
        }
        break;
    case UI_EVENT_SPELL_LIST_DOWN:
    case UI_EVENT_MOUSE_WHEEL_DOWN:
        if (Children.size() > VisibleListItems && TopOfList < Children.size() - VisibleListItems) {
            ++TopOfList;
            UpdateVisibleList(0.2f, 0.2f);
        }
        break;
    case UI_EVENT_SELECT:
        if (CMainGameComponent::Get() && CRedefinerList::CanAcceptChanges()) {
            if (CList::GetPreviousSelected().size() > 1) {
                CList::GetPreviousSelected().front()->ChangeState(6);
                CList::GetPreviousSelected().pop_front();
                CList::GetPreviousSelected().front()->ChangeState(3);
                CManager::GetInstance()->RemoveObserver(this);
            }
            CManager::GetInstance()->PlaySoundW(CManager::GetInstance()->GetMiscThingsDef()->SoundForward, 1);
            CManager::GetInstance()->SetChange(CManager::UI_CHANGE_ACCEPT);
            CUserProfileManager::Get().Save();
        }
        break;
    }
}
}
