// NUISystem::CObserver::ObserveEvent(EEvent event) -- add an event to the observed set; the first time event 25 is observed, notify through the pure handler
// Leaf: ?ObserveEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe @ 0x0052DA20, 78 bytes, `ret 4`; CObserver vtable slot 3 (0x01246020 +0x0c) and 30 derived vtables;
// Ego_r.pdb ?ObserveEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z.
// Body: it = EventsToObserve.find(event) (0x0052DF20), end() read, EventsToObserve.insert(event) (0x0052E230, result
// unused); if (event == 25 && it == end) the virtual slot 1 (+0x04, pure in CObserver -- `_purecall` 0x00BFEA08 in its
// vtable; name not recovered) with 25.
// Layout: retail STLport set<EEvent> EventsToObserve +0x04 (12 bytes), as 0x0052D9E0.
// Shape: /O2 (16-aligned entry); end() bound to a local before the insert, iterators with a user copy constructor.
#define FABLE_RETAIL_STLP_SET                  // nfb21 (DEF64): STLport set end()
#define FABLE_RETAIL_STLP_SET_FIND_TEMPLATE    // the set's inline member-template find wrapper
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE   // the tree's const member-template find, declaration only (0x0052DF20 self, longfind1)
#include <stdlib.h>
#include "stlport/fable_map.h"
namespace NUISystem {
enum EEvent { EVENT_NONE, EVENT_25 = 25 };
class CObserver {
public:
    virtual ~CObserver();
    virtual void HandleEvent(EEvent event) = 0;          // slot 1 (+0x04)
    virtual void ObserveAllEvents();                     // slot 2
    virtual void ObserveEvent(EEvent event);             // slot 3
    std::set<EEvent> EventsToObserve;                    // +0x04
    bool             PreventObservation;                 // +0x10
};
void CObserver::ObserveEvent(EEvent event)
{
    std::set<EEvent>::iterator it = EventsToObserve.find(event);
    std::set<EEvent>::iterator end = EventsToObserve.end();
    EventsToObserve.insert(event);
    if (event == EVENT_25 && it == end)
        HandleEvent(EVENT_25);
}
}