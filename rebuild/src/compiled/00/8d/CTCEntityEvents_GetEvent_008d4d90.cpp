// CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const [TEvent = NEntityEvents::CEventAttackedWithFlourishWithoutHittingAnything, TFilter = CFilter_Bind2<NEntityEvents::CIsEventCreatedBeforeOrOn, NEntityEvents::CIsEventCreatedAfter>] -- the newest flourish-attack-missed event (type 0x20) created on or before the first frame and after the second
// Leaf: ??$GetEvent@VCEventAttackedWithFlourishWithoutHittingAnything@NEntityEvents@@V?$CFilter_Bind2@VCIsEventCreatedBeforeOrOn@NEntityEvents@@VCIsEventCreatedAfter@2@@@@CTCEntityEvents@@QBE_NPAPAVCEventAttackedWithFlourishWithoutHittingAnything@NEntityEvents@@ABV?$CFilter_Bind2@VCIsEventCreatedBeforeOrOn@NEntityEvents@@VCIsEventCreatedAfter@2@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D4D90, 153 bytes (+ int3 padding to 160) (`ret 8`, bool in al).
// Callees: GetType (vtable slot 1), the count block DeleteFunc, operator delete 0x00BFE9BC; both frame filters inline.
// Model: `this` is engine/CTCEntityEvents.h (Events +0x0c, opaque there: read through the local STLport list model);
// the counted pointer, the event base and the filters are local models (CEventBase from Ego_r.pdb).
// Shape: the loop copies each counted pointer (count ++ / -- with the DeleteFunc + operator delete release on
// both exits); rend() is re-read through `this` every iteration; *out is stored before the copy is released.
// Scope (kit LF10_GETEVENT_1): the member is CTCEntityEvents::GetEvent on the shared header (Ego_r.pdb / FableWin.pdb
//   ??$GetEvent@...@CTCEntityEvents@@QBE...; the header's declaration opt-in, as the landed rows 0x0096BAC0 / 0x0096BC20), in place of a
//   made-up derived class CTCEntityEventsMethods; the event list is read through the same cast of the opaque Events member.
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL
#include "engine/CTCEntityEvents.h"

void __cdecl operator delete(void* block);            // 0x00BFE9BC

// CCountedPointer<T>: the object and its shared count block {RefCount, __fastcall DeleteFunc(Data), Data}.
#include "engine/CCountedPointer.h"

// NEntityEvents::CEventBase (Ego_r.pdb: vptr +0, WorldFrame +4); GetType is vtable slot 1.
struct CEventBase {
    virtual ~CEventBase();
    virtual long GetType() const;
    long WorldFrame;                                  // +0x04
};

// CTCEntityEvents::Events (+0x0c): STLport list<CCountedPointer<CEventBase> > (the node pointer at +0),
// walked newest first through a reverse_iterator (`*rit` is the node before the current one).
struct CEventList {
    struct SNode { SNode* _M_next; SNode* _M_prev; CCountedPointer<CEventBase> _M_data; };
    SNode* _M_node;
    struct reverse_iterator {
        SNode* current;
        reverse_iterator(SNode* node) : current(node) {}
        const CCountedPointer<CEventBase>& operator*() const { SNode* tmp = current->_M_prev; return tmp->_M_data; }
        reverse_iterator& operator++() { current = current->_M_prev; return *this; }
        bool operator!=(const reverse_iterator& o) const { return current != o.current; }
    };
    reverse_iterator rbegin() const { return reverse_iterator(_M_node); }
    reverse_iterator rend() const { return reverse_iterator(_M_node->_M_next); }
};

namespace NEntityEvents {
class CIsEventCreatedAfter { public:
    long WorldFrame;
    bool operator()(const CEventBase& event) const { return event.WorldFrame > WorldFrame; }
};
class CIsEventCreatedBeforeOrOn { public:
    long WorldFrame;
    bool operator()(const CEventBase& event) const { return event.WorldFrame <= WorldFrame; }
};
class CIsEventOfType { public:
    long Type;
    bool operator()(const CEventBase& event) const { return event.GetType() == Type; }
};
}
template <class A, class B> class CFilter_Bind2 { public:     // both filters, held by reference
    const A& First;
    const B& Second;
    template <class T> bool operator()(const T& event) const { return First(event) && Second(event); }
};
namespace NEntityEvents {
class CEventAttackedWithFlourishWithoutHittingAnything : public CEventBase { public: enum { EventType = 0x20 }; };
}


// The newest event of TEvent's type that passes the filter: stored to *out, true; false when none.
template <class TEvent, class TFilter>
bool CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const
{
    for (CEventList::reverse_iterator it = (*(const CEventList*)Events).rbegin(); it != (*(const CEventList*)Events).rend(); ++it)
    {
        CCountedPointer<CEventBase> event = *it;
        if (event->GetType() == TEvent::EventType && filter(*(TEvent*)event.Data))
        {
            *out = (TEvent*)event.Data;
            return true;
        }
    }
    return false;
}

template bool CTCEntityEvents::GetEvent<NEntityEvents::CEventAttackedWithFlourishWithoutHittingAnything, CFilter_Bind2<NEntityEvents::CIsEventCreatedBeforeOrOn, NEntityEvents::CIsEventCreatedAfter> >(NEntityEvents::CEventAttackedWithFlourishWithoutHittingAnything**, const CFilter_Bind2<NEntityEvents::CIsEventCreatedBeforeOrOn, NEntityEvents::CIsEventCreatedAfter>&) const;