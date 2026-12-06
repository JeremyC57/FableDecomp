// Behaviour test for 0x005367F3 NUISystem::CList::Update (DEF23 port): model plus the body verbatim from the row, the engine types stubbed under the
// engine/NUISystem_CList.h / NUISystem_CUIDef.h names (UseViewArea, GPreviousSelected, Get(Current|Target)StateIndex, IgnoreEvent,
// ComputeScrollBarZoom / ComputeScrollBarPosition, ChangedStateLastUpdate, the CChangingStateComponent base update).
// Checks: when the def uses a view area and this list heads CList::GPreviousSelected, the layout refreshes run once, a scroll bar
// not targeting state 1 is sent there, and every scrolling child other than the selected one that is in and targeting state 3
// is sent to 4, stops observing events 2..5 and gets ten 0.2f updates; otherwise none of that happens. Then the base update always
// runs, and when the state change is finished: 6 -> ChangeState(0); 5 -> ChangeState(3) plus the selected child to 3;
// 0 / 3 run the inactive / selected actions. The temporary def is released.
#include "fable_compiler.h"
#include <stdio.h>
#include <string.h>
#ifndef _MSC_VER
#define __forceinline inline
#define _snprintf snprintf
#endif
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static int g_destroyed = 0, g_baseUpdates = 0, g_refreshes = 0;
static void* g_lastActions = 0; static int g_actionsRun = 0;
namespace std {
template <class T> struct _List_node { _List_node* _M_next; _List_node* _M_prev; T _M_data; };
template <class T> class list {
public:
    _List_node<T>* _M_node;
    bool empty() const { return _M_node->_M_next == _M_node; }
    T& front() { return _M_node->_M_next->_M_data; }
};
}
namespace NUISystem {
enum EState { UI_STATE_INACTIVE=0, UI_STATE_ACTIVE=1, UI_STATE_DEAD=2, UI_STATE_SELECTED=3, UI_STATE_UNSELECTED=4, UI_STATE_LIST_ACTIVE=5, UI_STATE_LIST_INACTIVE=6 };
enum EEvent { UI_EVENT_UP=0, UI_EVENT_DOWN=1, UI_EVENT_LEFT=2, UI_EVENT_RIGHT=3, UI_EVENT_SELECT=4, UI_EVENT_BACK=5 };
struct CRefCounted {
    long m_count;
    FABLE_FORCEINLINE void DecRef() { --m_count; }
    FABLE_FORCEINLINE long GetRefCount() const { return m_count; }
};
struct CDefVirtual {
    virtual void v00() { }
    virtual void DestroySelf() { ++g_destroyed; }
};
class CUIDef : public CDefVirtual, public CRefCounted { public:
    FABLE_FORCEINLINE void ReleaseTemporary() { DecRef(); if (GetRefCount() == 0) DestroySelf(); }
    bool UseViewArea;
};
template <class T> class CDefPointer {
public:
    T* Object;
    CDefPointer() : Object(0) {}
    CDefPointer(const CDefPointer& o) : Object(o.Object) { if (Object) const_cast<CUIDef*>(Object)->m_count++; }   // model: counted copy (no NRVO under /Od)
    T* operator->() const { return Object; }
    FABLE_FORCEINLINE ~CDefPointer() { if (Object) const_cast<CUIDef*>(Object)->ReleaseTemporary(); }
};
class CComponent;
class CList;
std::list<CList*> GPreviousSelected;
struct CActionList { int Id; };
struct CObserver {
    unsigned int States;
    CObserver() : States(0) { }
    virtual void ObserveEvent(long e) { States |= 1u << e; }
    virtual void IgnoreEvent(long e) { States &= ~(1u << e); }
};
struct CComponentBase {
    long State, Target, Changes, LastChange, ChildUpdates; float LastTime;
    CUIDef* Def; bool Finished;
    CComponentBase() : State(0), Target(0), Changes(0), LastChange(-1), ChildUpdates(0), LastTime(0), Def(0), Finished(false) { }
    virtual void Update(float time) { ++ChildUpdates; LastTime = time; }
    virtual void ChangeState(long state) { ++Changes; LastChange = state; }
    virtual long GetCurrentStateIndex() { return State; }
    virtual long GetTargetStateIndex() { return Target; }
    virtual CDefPointer<const CUIDef> LoadAndReturnDef() const { CDefPointer<const CUIDef> p; Def->m_count++; p.Object = Def; return p; }
    virtual void ExecuteActions(CActionList* actions) { ++g_actionsRun; g_lastActions = actions; }
    virtual bool ChangedStateLastUpdate() { return Finished; }
    virtual void ComputeChildrenVisibility() { ++g_refreshes; }
    virtual void ComputeScrollBarPosition() { g_refreshes += 10; }
    virtual void ComputeScrollBarZoom() { g_refreshes += 100; }
};
class CComponent : public CComponentBase, public CObserver { public:
    long CurrentState;
    CComponent() : CurrentState(0) { }
};
class CChangingStateComponent : public CComponent { public:
    void Update(float time);
};
void CChangingStateComponent::Update(float time) { (void)time; ++g_baseUpdates; }
struct TestChild : CComponent {
    void Update(float time) { CComponentBase::Update(time); }
};
template <class T> struct Vector {
    T* _M_start; T* _M_finish; T* _M_end_of_storage;
    unsigned int size() const { return (unsigned int)(_M_finish - _M_start); }
    T& operator[](unsigned int n) { return *(_M_start + n); }
};
class CList : public CChangingStateComponent { public:
    long                SelectedChild;
    float               LastInputTime;
    Vector<CComponent*> ScrollingChildren;
    Vector<CComponent*> NonScrollingChildren;
    CActionList*        PActionsOnInactive;
    CActionList*        PActionsOnSelected;
    CComponent*         PScrollBar;
    void Update(float time);
};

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
}
using namespace NUISystem;

int main()
{
    CUIDef def; def.m_count = 1; def.UseViewArea = true;
    TestChild kids[4]; CComponent* arr[4];
    for (int i = 0; i < 4; ++i) { arr[i] = &kids[i]; kids[i].State = 3; kids[i].Target = 3; kids[i].States = 0x3f; }
    kids[2].Target = 4;                                 // not targeting 3: left alone
    TestChild bar; bar.Target = 0;
    CList list; list.Def = &def; list.SelectedChild = 1;
    list.ScrollingChildren._M_start = arr; list.ScrollingChildren._M_finish = arr + 4; list.ScrollingChildren._M_end_of_storage = arr + 4;
    CActionList inactive = { 1 }, selected = { 2 };
    list.PActionsOnInactive = &inactive; list.PActionsOnSelected = &selected; list.PScrollBar = &bar;
    std::_List_node<CList*> head, node;
    head._M_next = &node; head._M_prev = &node; node._M_next = &head; node._M_prev = &head; node._M_data = &list;
    GPreviousSelected._M_node = &head;

    list.Update(1.5f);                                  // active, state change not finished
    CHECK(g_refreshes == 111);
    CHECK(bar.Changes == 1 && bar.LastChange == 1);
    CHECK(kids[0].LastChange == 4 && kids[0].States == 0x03 && kids[0].ChildUpdates == 10 && kids[0].LastTime == 0.2f);
    CHECK(kids[3].LastChange == 4 && kids[3].States == 0x03 && kids[3].ChildUpdates == 10);
    CHECK(kids[1].Changes == 0 && kids[1].States == 0x3f && kids[1].ChildUpdates == 0);   // the selected child
    CHECK(kids[2].Changes == 0 && kids[2].States == 0x3f && kids[2].ChildUpdates == 0);
    CHECK(g_baseUpdates == 1 && g_actionsRun == 0 && list.Changes == 0);
    CHECK(def.m_count == 1 && g_destroyed == 0);

    bar.Target = 1; kids[0].Changes = 0; kids[0].State = 2;
    list.Update(1.0f);                                  // bar already targeting 1; child 0 no longer in 3
    CHECK(bar.Changes == 1 && kids[0].Changes == 0 && kids[3].Changes == 2);   // kids[3] still 3/3 so sent again
    CHECK(g_refreshes == 222 && g_baseUpdates == 2);

    def.UseViewArea = false; kids[3].Changes = 0;
    list.Update(1.0f);                                  // the def uses no view area: nothing refreshed
    CHECK(g_refreshes == 222 && kids[3].Changes == 0 && g_baseUpdates == 3);
    def.UseViewArea = true; CList other; node._M_data = &other;
    list.Update(1.0f);                                  // not the front of GPreviousSelected
    CHECK(g_refreshes == 222 && kids[3].Changes == 0 && g_baseUpdates == 4);
    head._M_next = &head;
    list.Update(1.0f);                                  // empty GPreviousSelected
    CHECK(g_refreshes == 222 && g_baseUpdates == 5);

    list.Finished = true;
    list.CurrentState = 6; list.Update(0); CHECK(list.LastChange == 0 && list.Changes == 1 && g_actionsRun == 0);
    list.CurrentState = 5; kids[1].Changes = 0; list.Update(0);
    CHECK(list.LastChange == 3 && list.Changes == 2 && kids[1].Changes == 1 && kids[1].LastChange == 3 && g_actionsRun == 0);
    list.CurrentState = 0; list.Update(0); CHECK(g_actionsRun == 1 && g_lastActions == &inactive && list.Changes == 2);
    list.CurrentState = 3; list.Update(0); CHECK(g_actionsRun == 2 && g_lastActions == &selected);
    list.CurrentState = 5; list.ScrollingChildren._M_finish = arr; kids[1].Changes = 0; list.Update(0);
    CHECK(list.Changes == 3 && kids[1].Changes == 0);   // no children: selected child untouched
    CHECK(def.m_count == 1 && g_destroyed == 0);
    def.m_count = 0; list.Update(0); CHECK(g_destroyed == 1);   // last reference released by the temporary
    char line[64];
    _snprintf(line, sizeof(line), "005367f3_TEST %s", g_fail ? "FAIL" : "PASS");
    puts(line);
    return g_fail ? 1 : 0;
}