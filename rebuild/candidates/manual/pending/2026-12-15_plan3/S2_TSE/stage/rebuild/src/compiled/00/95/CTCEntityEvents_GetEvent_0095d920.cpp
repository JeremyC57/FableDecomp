// CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const [TEvent = NEntityEvents::CEventFiredShot, TFilter = NEntityEvents::CIsEventCreatedAfter] -- the newest event of type 0x26 (CEventFiredShot) created after the filter's frame
// Grade: RELOCATION_MATCH (137v137) -- retry12, model from chunk 337: the walk uses the real STLport reverse_iterator (a copied base const_iterator, decremented for *rit, compared through base()); the hand-folded reverse walk left the iterator/event registers swapped (ebx/edi)
// Leaf: ??$GetEvent@VCEventFiredShot@NEntityEvents@@VCIsEventCreatedAfter@2@@CTCEntityEvents@@QBE_NPAPAVCEventFiredShot@NEntityEvents@@ABVCIsEventCreatedAfter@2@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0095D920, 137 bytes (`ret 8`, bool in al).
// Callees: GetType (vtable slot 1), the count block DeleteFunc, operator delete 0x00BFE9BC.
// Identity: event type 0x26 is the constant GetType of CEventFiredShot (its RTTI vtable slot 1).
// Model: `this` is engine/CTCEntityEvents.h (Events +0x0c, opaque there: read through the local STLport list model);
// the counted pointer, the event base and the filters are local models (CEventBase from Ego_r.pdb).
// Shape: the loop copies each counted pointer (count ++ / -- with the DeleteFunc + operator delete release on
// both exits); rend() is re-read through `this` every iteration; *out is stored before the copy is released.
// Name fix (PLAN3 S2 port): Ego_r.pdb / FableWin.pdb ??$GetEvent@..@CTCEntityEvents@@QBE_N..@Z: the member template is CTCEntityEvents's
//   own (header opt-in FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL, as 0x0096BAC0), was the derived stand-in CTCEntityEventsMethods.
//   Row debt kept: the local event-list model over the flattened layout.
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
    struct const_iterator {
        SNode* _M_node;
        const_iterator(SNode* node) : _M_node(node) {}
        const CCountedPointer<CEventBase>& operator*() const { return _M_node->_M_data; }
        const_iterator& operator--() { _M_node = _M_node->_M_prev; return *this; }
        bool operator!=(const const_iterator& o) const { return _M_node != o._M_node; }
    };
    struct reverse_iterator {
        const_iterator current;
        reverse_iterator(const_iterator it) : current(it) {}
        const CCountedPointer<CEventBase>& operator*() const { const_iterator tmp = current; return *--tmp; }
        reverse_iterator& operator++() { --current; return *this; }
        const_iterator base() const { return current; }
        bool operator!=(const reverse_iterator& o) const { return base() != o.base(); }
    };
    const_iterator begin() const { return const_iterator(_M_node->_M_next); }
    const_iterator end() const { return const_iterator(_M_node); }
    reverse_iterator rbegin() const { return reverse_iterator(end()); }
    reverse_iterator rend() const { return reverse_iterator(begin()); }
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
class CEventFiredShot : public CEventBase { public: enum { EventType = 0x26 }; };
}

// the event list over the flattened layout
static inline const CEventList& GetEventList(const CTCEntityEvents& events) { return *(const CEventList*)events.Events; }

// The newest event of TEvent's type that passes the filter: stored to *out, true; false when none.
template <class TEvent, class TFilter>
bool CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const
{
    for (CEventList::reverse_iterator it = GetEventList(*this).rbegin(); it != GetEventList(*this).rend(); ++it)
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

template bool CTCEntityEvents::GetEvent<NEntityEvents::CEventFiredShot, NEntityEvents::CIsEventCreatedAfter >(NEntityEvents::CEventFiredShot**, const NEntityEvents::CIsEventCreatedAfter&) const;