// CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const [TEvent = NEntityEvents::CEventHitBy, TFilter = CFilter_Bind2<NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsHitEventHitAndKnockedDownBy>] -- the newest "hit by" event created after the frame whose attacker is the filter's thing and that knocked the target down
// Leaf: ??$GetEvent@VCEventHitBy@NEntityEvents@@V?$CFilter_Bind2@VCIsEventCreatedAfter@NEntityEvents@@VCIsHitEventHitAndKnockedDownBy@2@@@@CTCEntityEvents@@QBE_NPAPAVCEventHitBy@NEntityEvents@@ABV?$CFilter_Bind2@VCIsEventCreatedAfter@NEntityEvents@@VCIsHitEventHitAndKnockedDownBy@2@@@@Z
// Name fix (P4A round 23, GetEvent unit): the member template is CTCEntityEvents's own (header opt-in
//   FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL, the agentNF5 route of 0x0096BAC0), was the derived stand-in CTCEntityEventsMethods; the event
//   list is read through the same file-local GetEventList helper.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0094E480, 173 bytes (+ int3 padding to 176) (`ret 8`, bool in al).
// Callees: GetType (vtable slot 1), CEventHitBase attacker 0x00810FC0 / knocked-down 0x00810F00 accessors, the count
// block DeleteFunc, operator delete 0x00BFE9BC.
// Model: `this` is engine/CTCEntityEvents.h (Events +0x0c, opaque there: read through the local STLport list model);
// the counted pointer, the event base and the filters are local models (CEventBase from Ego_r.pdb).
// Shape: the loop copies each counted pointer (count ++ / -- with the DeleteFunc + operator delete release on
// both exits); rend() is re-read through `this` every iteration; *out is stored before the copy is released.
// Name fix (agentNF23): the accessors are NEntityEvents::CEventHitBase's (Ego_r.pdb): 0x00810FC0 ?GetPHitBy@CEventHitBase@NEntityEvents@@QBEPAVCThing@@XZ (Ego_r 0x008070E0 / FableWin 0x025A7C50) and 0x00810F00 ?IsKnockDown@CEventHitBase@NEntityEvents@@QBE_NXZ (Ego_r 0x00807020; the spelling 00970190 binds); was the stand-in CEventHitByMethods::GetAttacker / WasKnockedDown returning NEntityEvents::CThing*.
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
// CEventHitBase accessors (out of line): the attacker and the knocked-down flag of the hit parameters.
}
class CThing;
namespace NEntityEvents {
class CEventHitBase : public CEventBase { public:   // Ego_r.pdb NEntityEvents::CEventHitBase (PHitParams +0x08)
    CThing* GetPHitBy() const;                        // 0x00810FC0: PHitParams->PThingHitting.GetPItem()
    bool IsKnockDown() const;                         // 0x00810F00: PHitParams byte +0x1a
};
class CIsHitEventHitAndKnockedDownBy { public:
    CThing* Attacker;
    bool operator()(const CEventBase& event) const
    {
        const CEventHitBase& hit = (const CEventHitBase&)event;
        return hit.GetPHitBy() == Attacker && hit.IsKnockDown();
    }
};
class CIsHitEventHitByExplosion { public:
    long Data;
    bool operator()(const CEventBase& event) const;   // 0x00810F60
};
}
namespace NEntityEvents {
class CEventHitBy : public CEventBase { public: enum { EventType = 0x1 }; };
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

template bool CTCEntityEvents::GetEvent<NEntityEvents::CEventHitBy, CFilter_Bind2<NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsHitEventHitAndKnockedDownBy> >(NEntityEvents::CEventHitBy**, const CFilter_Bind2<NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsHitEventHitAndKnockedDownBy>&) const;