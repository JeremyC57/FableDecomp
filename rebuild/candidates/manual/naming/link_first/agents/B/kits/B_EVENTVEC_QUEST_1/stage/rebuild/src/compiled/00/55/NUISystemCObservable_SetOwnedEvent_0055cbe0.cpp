// NUISystem::CObservable::SetOwnedEvent(CObserver* owner, EEvent event) -- forward event to the observer that owns it: copy the Observers list, then for each entry that is the owner and is observing the event call its ProcessEvent(event)
// Leaf: ?SetOwnedEvent@CObservable@NUISystem@@UAEXPAVCObserver@2@W4EEvent@2@@Z
// Pick-any: this TU also carries an unused copy of ??0?$_List_base@PAVCObserver@NUISystem@@V?$allocator@PAVCObserver@NUISystem@@@std@@@std@@QAE@ABV?$allocator@PAVCObserver@NUISystem@@@1@@Z
// Pick-any: (retail 0x0042AC0A, size mode; here /O2), byte for byte that of the landed row 0x0055CB10.
// Pick-any: this TU also carries an unused copy of ??1?$list@PAVCObserver@NUISystem@@V?$allocator@PAVCObserver@NUISystem@@@std@@@std@@QAE@XZ
// Pick-any: (5 bytes, a jump to ~_List_base 0x0042AC25), byte for byte that of the landed row 0x0041E3F6.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055CBE0, 141 bytes, `ret 8` (thiscall: owner, event); vtable 0x01230044 slot 1.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the local list's sentinel and nodes), the list's out-of-line
//   `_M_insert_dispatch(pos, first, last, const __false_type&)` 0x0055CE90 (`ret 10h`, catalogued
//   "LinkedList_CopyElements"; modelled as a same-TU noinline body that never touches `this`, so, as in retail, ecx and
//   the tag reference both point at the `event` argument slot, and `event` is re-read from it after the call),
//   CObserver::IsObservingEvent (slot 2, +8), CObserver::ProcessEvent (slot 1, +4).
// Label correction: catalogued as "LinkedList_FilterByPredicate"; Ego_r.pdb
//   `?SetOwnedEvent@CObservable@NUISystem@@UAEXPAVCObserver@2@W4EEvent@2@@Z`.
// Layout: CObservable { vptr, STLport list<CObserver*> Observers +0x04 (the sentinel pointer only) } as in the landed
//   CObservable::RemoveAllObservers 0x0055C950, from engine/NUISystem_CObservable.h.
// Shape: STLport 4.x list copy constructor inlined (`_List_base` allocates the self-linked sentinel, then
//   `insert(begin(), x.begin(), x.end())` -> `_M_insert_dispatch`), the loop re-reads the node data for the second
//   virtual call, and `~_List_base` is the inline clear + sentinel free (recipe of the landed 0x00A84470).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE   // _M_insert_dispatch 0x0055CE90, called
#include "stlport/fable_containers.h"
namespace NUISystem { class CObserver; }
// Fidelity: scaffolding, not retail. Three inline, pick-any specializations for this row's unused copies of _List_base<CObserver*>::clear and ~_List_base, which SetOwnedEvent
// expands. Their homes 0x0042A1E3 (39 bytes) and 0x0042AC25 (23 bytes) are size-mode bodies; the row's own end-of-TU instances have 47 and 62 bytes, and a link that took them
// before the homes would not keep retail's bytes. An explicit specialization takes the optimize mode at its own point. Bodies: clear and ~_List_base of
// stlport/fable_containers.h token for token with the types filled in; same callee (free 0x00BFEA14, clear 0x0042A1E3). Failed forms: extern template on the class
// list or _List_base (the copies stay), on the two members (SetOwnedEvent then calls ~_List_base: 130 bytes against 141) or on clear alone (147); the landed opt-ins
// of the shared list have none for clear that keeps it inline and emits no copy.
// ~list is specialized for the same reason: its implicit instance would expand both members (62 bytes); here it is the
// 5-byte jump that the landed rows have.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
typedef NUISystem::CObserver* CObserverPointer;
template<> inline void _List_base<CObserverPointer, allocator<CObserverPointer> >::clear() {
    _List_node<CObserverPointer>* cur=(_List_node<CObserverPointer>*)_M_node._M_data->_M_next;
    while(cur!=_M_node._M_data) {
        _List_node<CObserverPointer>* tmp=cur;
        cur=(_List_node<CObserverPointer>*)cur->_M_next;
        tmp->_M_data.~CObserverPointer();
        _M_node.deallocate(tmp,1);
    }
    _M_node._M_data->_M_next=_M_node._M_data;
    _M_node._M_data->_M_prev=_M_node._M_data;
}
template<> inline _List_base<CObserverPointer, allocator<CObserverPointer> >::~_List_base() { clear();_M_node.deallocate(_M_node._M_data,1); }
template<> inline list<CObserverPointer, allocator<CObserverPointer> >::~list() { }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/NUISystem_CObservable.h"
#include "engine/CObserver.h"

namespace NUISystem {
void CObservable::SetOwnedEvent(CObserver* owner, EEvent event)
{
    std::list<CObserver*> observers(Observers);
    for (std::list<CObserver*>::iterator it = observers.begin(); it != observers.end(); ++it) {
        if (*it == owner && (*it)->IsObservingEvent(event))
            (*it)->ProcessEvent(event);
    }
}
}
