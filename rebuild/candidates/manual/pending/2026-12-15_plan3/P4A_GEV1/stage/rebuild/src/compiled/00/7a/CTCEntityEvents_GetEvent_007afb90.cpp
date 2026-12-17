// CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const [TEvent = const NEntityEvents::CEventHitBy, TFilter = CFilter_Bind2<NEntityEvents::CIsHitEventHitByMelee, NEntityEvents::CIsHitEventHitBy>] -- the newest CEventHitBy event (type 0x1) that was a melee strike (0x00810F80), whose hitting thing is the held one
// Leaf: ??$GetEvent@$$CBVCEventHitBy@NEntityEvents@@V?$CFilter_Bind2@VCIsHitEventHitByMelee@NEntityEvents@@VCIsHitEventHitBy@2@@@@CTCEntityEvents@@QBE_NPAPBVCEventHitBy@NEntityEvents@@ABV?$CFilter_Bind2@VCIsHitEventHitByMelee@NEntityEvents@@VCIsHitEventHitBy@2@@@@Z
// Name fix (P4A round 23, GetEvent unit): the member template is CTCEntityEvents's own (header opt-in
//   FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL, the agentNF5 route of 0x0096BAC0), was the derived stand-in CTCEntityEventsMethods; the event
//   list is read through the same file-local GetEventList helper.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007AFB90, 164 bytes (+ int3 padding to 176) (`ret 8`, bool in al).
// Callees: GetType (vtable slot 1), the filter callees named below, the count block DeleteFunc, operator delete 0x00BFE9BC.
// Model: `this` is engine/CTCEntityEvents.h (Events +0x0c, opaque there: read through the local STLport list model);
// the counted pointer, the event classes and the filters are local models (CEventBase / CEventHitBase / filter
// sizes from Ego_r.pdb: the empty filters are 1 byte, the CFilter_BindN hold their filters by reference).
// Shape: the loop copies each counted pointer (count ++ / -- with the DeleteFunc + operator delete release on
// both exits); rend() is re-read through `this` every iteration; *out is stored before the copy is released.
// Name fix (agentNF23): 0x00810FC0 is ?GetPHitBy@CEventHitBase@NEntityEvents@@QBEPAVCThing@@XZ (Ego_r 0x008070E0 / FableWin 0x025A7C50; the landed row 0x00810FC0); was the local spelling GetPThingHitting.
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL
#include "engine/CTCEntityEvents.h"

void __cdecl operator delete(void* block);            // 0x00BFE9BC

// CCountedPointer<T>: the object and its shared count block {RefCount, __fastcall DeleteFunc(Data), Data}.
#include "engine/CCountedPointer.h"

// Retail CThing (local model: retail sits 0x10 below Ego_r.pdb from ThingTypeFlags on):
// DefGlobalIndex +0x8c [PDB +0x9c], the state bit byte +0x91 [PDB +0xa1] (Dead = 0x01).
#include "engine/CThing.h"

namespace NEntityEvents {
// NEntityEvents::CEventBase (Ego_r.pdb: vptr +0, WorldFrame +4); GetType is vtable slot 1.
class CEventBase { public:
    virtual ~CEventBase();
    virtual long GetType() const;                     // slot 1
    virtual void OnAdd(const CTCEntityEvents& events);
    virtual long GetLifeTime() const;
    virtual bool IsReadyToDie() const;
    long WorldFrame;                                  // +0x04
};
struct CHitParameters;
// CEventHitBase (Ego_r.pdb): PHitParams CCountedPointer<CHitParameters> at +8; IsFlourish is slot 5.
// The accessors read retail CHitParameters (STLport map/vector 12 bytes: PThingHitting +0x50, PWeapon +0x58).
class CEventHitBase : public CEventBase { public:
    virtual bool IsFlourish() const;                  // slot 5: PHitParams->Flourish (+0x1d)
    CCountedPointer<CHitParameters> PHitParams;       // +0x08
    CThing* GetPHitBy() const;                        // 0x00810FC0: PHitParams->PThingHitting.GetPItem()
    CThing* GetPWeapon() const;                       // 0x00810FD0: PHitParams->PWeapon.GetPItem()
    bool IsKnockDown() const;                         // 0x00810F00: PHitParams->KnockDown (+0x1a)
    bool IsDecapitate() const;                        // 0x00810F10: PHitParams->Decapitate (+0x1b)
};

class CEventHitBy : public CEventHitBase { public: enum { EventType = 0x1 }; };              // GetType 0x0083AF50
class CIsHitEventHitBy { public:                           // the hitting thing is the one held
    CThing* Thing;
    bool operator()(const CEventHitBase* event) const { return event->GetPHitBy() == Thing; }
};
class CIsHitEventHitByMelee { public:
    bool operator()(const CEventHitBase* event) const;   // 0x00810F80 (PHitParams damage-map melee test)
};
}
template <class A, class B> class CFilter_Bind2 { public:     // every filter, held by reference
    const A& First;
    const B& Second;
    template <class T> bool operator()(T event) const { return First(event) && Second(event); }
};
// CTCEntityEvents::Events (+0x0c): STLport list<CCountedPointer<CEventBase> > (the node pointer at +0),
// walked newest first through STLport's reverse_iterator over the list iterator (`*rit` copies the base
// iterator and decrements the copy: that STLport form, not a hand-folded `current->_M_prev`, gives retail's
// register choice here; the hand-folded form is kept where it is the one that matches).
struct CEventList {
    struct SNode { SNode* _M_next; SNode* _M_prev; CCountedPointer<NEntityEvents::CEventBase> _M_data; };
    SNode* _M_node;
    struct const_iterator {                           // STLport _List_iterator
        SNode* _M_node;
        const_iterator(SNode* node) : _M_node(node) {}
        const CCountedPointer<NEntityEvents::CEventBase>& operator*() const { return _M_node->_M_data; }
        const_iterator& operator--() { _M_node = _M_node->_M_prev; return *this; }
        bool operator!=(const const_iterator& o) const { return _M_node != o._M_node; }
    };
    struct reverse_iterator {                         // STLport reverse_iterator: *it is *--(copy of base)
        const_iterator current;
        reverse_iterator(const_iterator it) : current(it) {}
        const CCountedPointer<NEntityEvents::CEventBase>& operator*() const { const_iterator tmp = current; return *--tmp; }
        reverse_iterator& operator++() { --current; return *this; }
        const_iterator base() const { return current; }
        bool operator!=(const reverse_iterator& o) const { return base() != o.base(); }
    };
    const_iterator begin() const { return const_iterator(_M_node->_M_next); }
    const_iterator end() const { return const_iterator(_M_node); }
    reverse_iterator rbegin() const { return reverse_iterator(end()); }
    reverse_iterator rend() const { return reverse_iterator(begin()); }
};

// the event list over the flattened layout
static inline const CEventList& GetEventList(const CTCEntityEvents& events) { return *(const CEventList*)events.Events; }

// The newest event of TEvent's type that passes the filter: stored to *out, true; false when none.
template <class TEvent, class TFilter>
bool CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const
{
    for (CEventList::reverse_iterator it = GetEventList(*this).rbegin(); it != GetEventList(*this).rend(); ++it)
    {
        CCountedPointer<NEntityEvents::CEventBase> event = *it;
        if (event->GetType() == TEvent::EventType && filter((TEvent*)event.Data))
        {
            *out = (TEvent*)event.Data;
            return true;
        }
    }
    return false;
}

template bool CTCEntityEvents::GetEvent<const NEntityEvents::CEventHitBy, CFilter_Bind2<NEntityEvents::CIsHitEventHitByMelee, NEntityEvents::CIsHitEventHitBy > >(const NEntityEvents::CEventHitBy**, const CFilter_Bind2<NEntityEvents::CIsHitEventHitByMelee, NEntityEvents::CIsHitEventHitBy >&) const;