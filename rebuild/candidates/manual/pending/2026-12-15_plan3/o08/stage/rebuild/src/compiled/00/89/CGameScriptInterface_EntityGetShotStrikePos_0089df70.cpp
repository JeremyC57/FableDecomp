// CGameScriptInterface::EntityGetShotStrikePos(const CScriptThing& entity, C3DVector& position) const -- where the last projectile struck the entity
// Retail 0x0089DF70, 128 bytes (Ego_r.pdb ?EntityGetShotStrikePos@CGameScriptInterface@@UBE_NABVCScriptThing@@AAVC3DVector@@@Z).
// Body: the entity's thing (CScriptThing slot 11) must exist, be alive (+0x91 bit 0 clear) and carry the
// entity-events component (interface 0x42: `test byte [eax+28h],4` on the presence bitset); the component is
// looked up in the thing's interface map (+0x44, CVectorMap LowerBound 0x0040F020, one-ternary end/hit pick) and
// asked for its last CEventShotStruck (CTCEntityEvents::GetEvent<NEntityEvents::CEventShotStruck,
// NEntityEvents::CEventFilter_None> 0x008AC7A0, event type 0x27); on success the event's StrikePos (+0x08,
// Ego_r.pdb CEventShotStruck) is copied out and the result is true.
// Shape: the component comes out of an inline out-parameter lookup (GetTCOut), which leaves it in eax until the
// pushes (`mov eax,[eax+4] ... mov ecx,eax`; a returned pointer loads straight into ecx). The lookup key, the event out pointer and the empty filter temporary all live in the dead `entity`
// argument slot. That needs GetEvent's body in this unit (it is: retail compiles 0x008AC7A0 here, see Unit below), seen
// out of line: VC7.1 then knows the out pointer and the empty filter are not captured. The LowerBound note below is unchanged.
// Leaf: ?EntityGetShotStrikePos@CGameScriptInterface@@UBE_NABVCScriptThing@@AAVC3DVector@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).

#include "fable_compiler.h"
#include "engine/C3DVector.h"

class CTCBase;
struct STCEntry {                                  // one CVectorMap<ETCInterfaceType, CTCBase*> element
    long     m_kind;
    CTCBase* m_pTC;
};
// Naming (NF437, 2026-11-25): the LowerBound split -- the row-local map stand-in CTCMap (?LowerBound@CTCMap@@QAEPAUSTCEntry@@ABK@Z) replaced by the shared
//   CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<..> > typedef of engine/CVectorMap.h that the landed AI rows use (0x00929F10): CThing::Components at +0x44 (0x10 bytes),
//   so the call binds the established ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@...@@QAE spelling at 0x0040F020.
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CTCMap;
// (the row-local inline Find(kind) of the stand-in is CVectorMap::Find (engine/CVectorMap.h) on the key temporary, then ->second)

// Same-TU stand-in for CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound (0x0040F020, STLport lower_bound over
// the 8-byte entries): the key is only read, so its address does not escape.

class CThing { public:
    unsigned char  _pad00[0x20];
    unsigned long  m_tcMask[8];                    // +0x20: which component kinds the thing holds
    unsigned char  _pad40[4];
    CTCMap         m_tcs;                          // +0x44
    unsigned char  _pad54[0x3D];                   // +0x54 (CVectorMap is 0x10)
    unsigned char  m_dead : 1;                     // +0x91 bit 0
    unsigned char  m_91_1 : 7;
    FABLE_FORCEINLINE unsigned long HasTC(long kind) const { return m_tcMask[kind >> 5] & (1UL << (kind & 31)); }
};

template <class T> FABLE_FORCEINLINE bool GetTCOut(CThing* thing, long kind, T** out)   // out-parameter lookup: the component stays in eax
{
    if (thing->HasTC(kind)) {
        *out = (T*)(CTCBase*)thing->m_tcs.Find((ETCInterfaceType)kind)->second;
        return true;
    }
    return false;
}

#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"

// Unit (PLAN3 o08): this translation unit also produces CTCEntityEvents::GetEvent<NEntityEvents::CEventShotStruck, NEntityEvents::CEventFilter_None>
//   (0x008AC7A0, the Option S thin row that includes this file): Ego_r.pdb and FableWin.pdb both list the two functions in
//   game_script_interface_actions.obj (Ego_r 0x008DC8A0 / 0x008EA220, FableWin 0x02A9AA40 / 0x02ACC460). CTCEntityEvents is
//   engine/CTCEntityEvents.h (flattened layout, Events +0x0c) with its const member template (opt-in FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL);
//   the event-list model and the body moved here from 0x008AC7A0's source (was a write-only stand-in body on a row-local CTCEntityEvents
//   model). Kept out of line as retail calls it (`call 0x008AC7A0`): auto_inline(off) + noinline, as before.
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL
#include "engine/CTCEntityEvents.h"

void __cdecl operator delete(void* block);            // 0x00BFE9BC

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
class CEventShotStruck : public CEventBase { public:  // Ego_r.pdb, 0x14 bytes
    enum { EventType = 0x27 };                        // GetType 0x007BEB10
    C3DVector StrikePos;                              // +0x08
};
class CEventFilter_None { public:
    CEventFilter_None() {}
    bool operator()(const CEventBase*) const { return true; }
};
}
// CTCEntityEvents::Events (+0x0c): STLport list<CCountedPointer<CEventBase> > (the node pointer at +0), walked newest first through
// STLport's reverse_iterator over the list iterator (`*rit` copies the base iterator and decrements the copy: that STLport form gives
// retail's register choice in 0x008AC7A0).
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

#pragma auto_inline(off)
// The newest event of TEvent's type that passes the filter: stored to *out, true; false when none (0x008AC7A0, graded through its thin row).
template <class TEvent, class TFilter>
__declspec(noinline) bool CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const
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
#pragma auto_inline(on)

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

bool CGameScriptInterface::EntityGetShotStrikePos(const CScriptThing& entity, C3DVector& position) const
{
    CThing* thing = entity.GetPThing();
    CTCEntityEvents* events;
    if (thing && !thing->m_dead && GetTCOut(thing, 0x42, &events))
    {
        NEntityEvents::CEventShotStruck* strike;
        if (events->GetEvent(&strike, NEntityEvents::CEventFilter_None()))
        {
            position = strike->StrikePos;
            return true;
        }
    }
    return false;
}
