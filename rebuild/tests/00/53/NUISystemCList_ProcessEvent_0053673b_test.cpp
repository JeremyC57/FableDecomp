// Behaviour test for 0x0053673B NUISystem::CList::ProcessEvent (DEF24 port): model plus the body verbatim from the row, the engine types stubbed
// under the engine/NUISystem_CList.h / NUISystem_CManager.h / NUISystem_CUIDef.h names (Time, LastInputTime, InputDelay, GetMouseDisabled,
// GetRestoring, LoadAndReturnDef, PartOfListTree, GPreviousSelected, ScrollUpProcess / ScrollDownProcess).
// Checks: nothing happens inside the input delay, for a mouse-movement event while the mouse is disabled, while the manager is restoring, or
// when the def is not part of a list tree and GPreviousSelected is not empty; otherwise event 0 scrolls up and 1 scrolls down, other events
// do nothing. The temporary def is released every time it is loaded.
#include "fable_compiler.h"
#include <stdio.h>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static int g_destroyed = 0, g_loads = 0, g_up = 0, g_down = 0;
namespace std {
template <class T> struct _List_node { _List_node* _M_next; _List_node* _M_prev; T _M_data; };
template <class T> class list {
public:
    _List_node<T>* _M_node;
    bool empty() const { return _M_node->_M_next == _M_node; }
};
}
namespace NUISystem {
enum EEvent { UI_EVENT_UP=0, UI_EVENT_DOWN=1, UI_EVENT_LEFT=2, UI_EVENT_MOUSE_MOVEMENT=25 };
struct CUIDef {
    long RefCount; bool PartOfListTree;
    virtual void DestroySelf() { ++g_destroyed; }
    FABLE_FORCEINLINE void ReleaseTemporary() { --RefCount; if (RefCount == 0) DestroySelf(); }
};
template <class T> class CDefPointer {
public:
    T* Object;
    CDefPointer() : Object(0) {}
    CDefPointer(const CDefPointer& o) : Object(o.Object) { if (Object) const_cast<CUIDef*>(Object)->RefCount++; }
    T* operator->() const { return Object; }
    FABLE_FORCEINLINE ~CDefPointer() { if (Object) const_cast<CUIDef*>(Object)->ReleaseTemporary(); }
};
class CManager {
public:
    bool MouseDisabled, Restoring;
    virtual bool GetMouseDisabled() { return MouseDisabled; }
    bool GetRestoring() { return Restoring; }
    static CManager* __fastcall GetInstance();
};
static CManager g_manager;
CManager* __fastcall CManager::GetInstance() { return &g_manager; }
class CList {
public:
    float Time, LastInputTime, InputDelay;
    CUIDef* Def;
    static std::list<CList*> GPreviousSelected;
    virtual CDefPointer<const CUIDef> LoadAndReturnDef() const { ++g_loads; CDefPointer<const CUIDef> p; Def->RefCount++; p.Object = Def; return p; }
    virtual void ScrollUpProcess() { ++g_up; }
    virtual void ScrollDownProcess() { ++g_down; }
    void ProcessEvent(EEvent event);
};
std::list<CList*> CList::GPreviousSelected;
// --- body verbatim from the row ---
void CList::ProcessEvent(EEvent event)
{
    if (Time - LastInputTime < InputDelay)
        return;
    if (CManager::GetInstance()->GetMouseDisabled() && event == UI_EVENT_MOUSE_MOVEMENT)
        return;
    if (CManager::GetInstance()->GetRestoring())
        return;
    bool ignore = !LoadAndReturnDef()->PartOfListTree && !GPreviousSelected.empty();
    if (ignore)
        return;
    switch (event)
    {
    case UI_EVENT_UP:
        ScrollUpProcess();
        break;
    case UI_EVENT_DOWN:
        ScrollDownProcess();
        break;
    }
}
}
using namespace NUISystem;
int main()
{
    std::_List_node<CList*> head; head._M_next = &head; head._M_prev = &head;
    std::_List_node<CList*> node; node._M_next = &head; node._M_prev = &head;
    CList::GPreviousSelected._M_node = &head;
    CUIDef def; def.RefCount = 1; def.PartOfListTree = false;
    CList l; l.Def = &def; l.Time = 10.0f; l.LastInputTime = 9.0f; l.InputDelay = 0.5f;
    g_manager.MouseDisabled = false; g_manager.Restoring = false;
    l.ProcessEvent(UI_EVENT_UP); CHECK(g_up == 1 && g_down == 0 && g_loads == 1);
    l.ProcessEvent(UI_EVENT_DOWN); CHECK(g_up == 1 && g_down == 1 && g_loads == 2);
    l.ProcessEvent(UI_EVENT_LEFT); CHECK(g_up == 1 && g_down == 1 && g_loads == 3);
    l.InputDelay = 2.0f; l.ProcessEvent(UI_EVENT_UP); CHECK(g_up == 1 && g_loads == 3);          // inside the input delay
    l.InputDelay = 0.5f;
    g_manager.MouseDisabled = true;
    l.ProcessEvent(UI_EVENT_MOUSE_MOVEMENT); CHECK(g_loads == 3);                               // mouse disabled + mouse movement
    l.ProcessEvent(UI_EVENT_UP); CHECK(g_up == 2 && g_loads == 4);                              // mouse disabled, other event
    g_manager.MouseDisabled = false; g_manager.Restoring = true;
    l.ProcessEvent(UI_EVENT_UP); CHECK(g_up == 2 && g_loads == 4);                              // restoring
    g_manager.Restoring = false;
    head._M_next = &node; head._M_prev = &node;                                                 // GPreviousSelected not empty
    l.ProcessEvent(UI_EVENT_UP); CHECK(g_up == 2 && g_loads == 5);                              // not part of a list tree: ignored
    def.PartOfListTree = true;
    l.ProcessEvent(UI_EVENT_DOWN); CHECK(g_down == 2 && g_loads == 6);
    CHECK(def.RefCount == 1 && g_destroyed == 0);                                               // every temporary released
    if (g_fail == 0) printf("0053673b_TEST PASS\n");
    return g_fail;
}
