// Leaf: ?Update@CList@NUISystem@@UAEXM@Z
// NUISystem::CList::Update(float time) -- per-frame list update: when the list's definition uses a view area (CUIDef::UseViewArea +0x220)
//   and this list is the front of CList::GPreviousSelected (0x013B8A98), run the three layout refreshes, send a scroll bar not targeting
//   ACTIVE there, and drop every scrolling child other than the selected one that is SELECTED and targeting SELECTED back to UNSELECTED
//   (stop observing LEFT / RIGHT / SELECT / BACK, ten 0.2f updates); then the base CChangingStateComponent update, and once the state
//   change is done: LIST_INACTIVE -> INACTIVE, LIST_ACTIVE -> SELECTED (plus the selected child), INACTIVE / SELECTED run their actions.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005367F3, length 573 bytes, `ret 4`. CList vftable 0x012462E4 slot 1 (Ego_r + FableWin).
// Callees: LoadAndReturnDef (slot 108, +0x1B0), slots 185 (+0x2E4) ComputeChildrenVisibility, 187 (+0x2EC) ComputeScrollBarZoom,
//   186 (+0x2E8) ComputeScrollBarPosition, GetTargetStateIndex (87, +0x15C), GetCurrentStateIndex (86, +0x158), ChangeState(unsigned long)
//   (48, +0xC0), CObserver::IgnoreEvent (CObserver slot 4 through the +4 subobject), Update (1), ChangedStateLastUpdate (137, +0x224),
//   ExecuteActions (131, +0x20C); NUISystem::CChangingStateComponent::Update @ 0x0052C7E0 (direct base call).
// Shape: the frame-pointer size TU of the sibling ChangePosition 0x00537956 (`optimize("y", off)` + `("s", on)`); the def pointer
//   temporary and the loop index share [ebp-4].
// PRIORITY def23 (DEF23, ruling 1 of landing_def22_er): was a row-local CComponentBase / CStateHolder / CList model (made-up slot names
//   IsFrontList, RemoveState, RefreshScrollBars / RefreshChildren; the base call named CComponent::Update); now the shared
//   engine/NUISystem_CList.h, engine/NUISystem_CUIDef.h and engine/CDefPointer.h.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT   // RN-DEF2-1 (def7): NUISystem::CList::GPreviousSelected 0x013B8A98 is the protected static (Ego_d 1V), as landed 0x0048573D / 0x0054AC90
#define FABLE_RETAIL_STLP_LIST
#include "engine/CDefPointer.h"
#include "engine/C2DVector.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CList.h"
using namespace NUISystem;

void CList::Update(float time)
{
    bool front = LoadAndReturnDef()->UseViewArea && !GPreviousSelected.empty() && this == GPreviousSelected.front();
    if (front)
    {
        ComputeChildrenVisibility();
        ComputeScrollBarZoom();
        ComputeScrollBarPosition();
        if (PScrollBar && PScrollBar->GetTargetStateIndex() != UI_STATE_ACTIVE)
            PScrollBar->ChangeState(UI_STATE_ACTIVE);
        for (unsigned long i = 0; i < ScrollingChildren.size(); ++i)
        {
            if (i != (unsigned long)SelectedChild
                && ScrollingChildren[i]->GetCurrentStateIndex() == UI_STATE_SELECTED
                && ScrollingChildren[i]->GetTargetStateIndex() == UI_STATE_SELECTED)
            {
                ScrollingChildren[i]->ChangeState(UI_STATE_UNSELECTED);
                ScrollingChildren[i]->IgnoreEvent(UI_EVENT_LEFT);
                ScrollingChildren[i]->IgnoreEvent(UI_EVENT_RIGHT);
                ScrollingChildren[i]->IgnoreEvent(UI_EVENT_SELECT);
                ScrollingChildren[i]->IgnoreEvent(UI_EVENT_BACK);
                for (int k = 0; k < 10; ++k)
                    ScrollingChildren[i]->Update(0.2f);
            }
        }
    }
    CChangingStateComponent::Update(time);
    if (ChangedStateLastUpdate())
    {
        if (CurrentState == UI_STATE_LIST_INACTIVE)
            ChangeState(UI_STATE_INACTIVE);
        if (CurrentState == UI_STATE_LIST_ACTIVE)
        {
            ChangeState(UI_STATE_SELECTED);
            if (ScrollingChildren.size() > 0)
                ScrollingChildren[SelectedChild]->ChangeState(UI_STATE_SELECTED);
        }
        if (CurrentState == UI_STATE_INACTIVE)
            ExecuteActions(PActionsOnInactive);
        if (CurrentState == UI_STATE_SELECTED)
            ExecuteActions(PActionsOnSelected);
    }
}
