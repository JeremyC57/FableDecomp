#ifndef FABLE_ENGINE_CCOMBATACTIONBASE_STLHELPERS_H
#define FABLE_ENGINE_CCOMBATACTIONBASE_STLHELPERS_H
// New header (agent BEH40; landing beh38 ruling 1, landing beh39 ruling 3): the strike-event list's for_each family of
// CCombatActionBase.cpp, moved here from the row-local models of 0x00857D10 (uWT).
// - std::_List_val / std::_List_const_iterator: Dinkumware SPELLING models only. Retail's list is the STLport one
//   (engine/CCombatActionBase.h StrikeEvents: one sentinel pointer, node {next, prev, value}); both PDBs spell its iterator
//   instances with the Dinkumware names (FableWin 0x0282EE40 for_each over `_List_const_iterator<_List_val<T,allocator<T> > >`,
//   Ego_r 0x0083AD80 `_For_each` over `_List_unchecked_const_iterator<..>`). The iterator is one node pointer built from the
//   STLport node; no user copy ctor (STLport's const_iterator copy is implicit: callers pass it with `push reg`).
//   The non-const `_List_iterator<_List_val<..> >` (FableWin 0x0282EFA0, the 0x0085A9C0 twin) cannot be declared here: STLport's
//   two-parameter std::_List_iterator (stlport/fable_containers.h) owns that name (HEADER_REQUESTS).
// - CGetActiveStrikeEventThatIsFirstToFinish: the anonymous-namespace functor of CCombatActionBase.cpp (FableWin 0x0282BF40 ctor
//   `(long)`, 0x0282BF80 GetResult `QBEPBV..CStrikeEvent`, 0x0282FD70 operator() taking `const CCountedPointer<CStrikeEvent>&`;
//   Ego_r struct_layouts: CurrentFrame +0, PBestStrikeEvent +4, SmallestEndFrame +8, 12 bytes). Its copy ctor is implicit
//   (callers build the temporary in registers and copy it into the argument slot: `sub esp,0Ch ; mov ebx,esp`). The `?A0x` hash
//   of the anonymous namespace is per TU (ours differ from retail's ad05d24c).
// - std::for_each: declared only; its body is STLport's (stlport/fable_algorithm.h FABLE_RETAIL_STLP_FOR_EACH_BODY), visible
//   only in the for_each COMDAT rows. operator() is expanded only there too: FABLE_RETAIL_STRIKE_EVENT_FOR_EACH_BODY.
// - FABLE_RETAIL_CCOMBATACTIONBASE_GETPACTIVESTRIKEEVENT_INLINE: the const GetPActiveStrikeEvent (`?GetPActiveStrikeEvent@CCombatActionBase@@IBEPBVCStrikeEvent@1@XZ`, Ego_r 0x008371A0 +
//   FableWin 0x0282BE60, protected const; retail out of line at 0x00856E10 and expanded in every const caller of CCombatActionBase.cpp).
// The includer defines the full-PDB CCombatActionBase.h branch macros (e.g. FABLE_RETAIL_KRAKEN_ROAR,
// FABLE_RETAIL_COMBAT_POSSIBLE_STRIKE) before including this header.
#include "engine/CCombatActionBase.h"

namespace std {
template <class _Ty, class _Alloc> class _List_val {
public:
    typedef _Ty value_type;
};
template <class _Mylist> class _List_const_iterator {
public:
    typedef typename _Mylist::value_type value_type;
    _List_const_iterator(_List_node_base* _Pnode) : _Ptr(_Pnode) { }
    const value_type& operator*() const { return static_cast<_List_node<value_type>*>(_Ptr)->_M_data; }
    _List_const_iterator& operator++() { _Ptr = _Ptr->_M_next; return *this; }
    bool operator!=(const _List_const_iterator& _Right) const { return _Ptr != _Right._Ptr; }
    _List_node_base* _Ptr;
};
template <class _InIt, class _Fn1> _Fn1 FABLE_FASTCALL for_each(_InIt _First, _InIt _Last, _Fn1 _Func);
}

namespace {
class CGetActiveStrikeEventThatIsFirstToFinish {
public:
    CGetActiveStrikeEventThatIsFirstToFinish(long current_frame)
        : CurrentFrame(current_frame), PBestStrikeEvent(0), SmallestEndFrame(1000000) { }
#ifdef FABLE_RETAIL_STRIKE_EVENT_FOR_EACH_BODY
    void operator()(const CCountedPointer<CCombatActionBase::CStrikeEvent>& strike_event)
    {
        if (strike_event->IsActive(CurrentFrame) && strike_event->EndFrame < SmallestEndFrame) {
            PBestStrikeEvent = strike_event.Get();
            SmallestEndFrame = strike_event->EndFrame;
        }
    }
#else
    void operator()(const CCountedPointer<CCombatActionBase::CStrikeEvent>& strike_event);
#endif
    const CCombatActionBase::CStrikeEvent* GetResult() const { return PBestStrikeEvent; }
private:
    long CurrentFrame;                                      // +0x00
    CCombatActionBase::CStrikeEvent* PBestStrikeEvent;      // +0x04
    long SmallestEndFrame;                                  // +0x08
};
}

typedef std::_List_const_iterator<std::_List_val<CCountedPointer<CCombatActionBase::CStrikeEvent>,
    std::allocator<CCountedPointer<CCombatActionBase::CStrikeEvent> > > > CStrikeEventConstIterator;

#ifdef FABLE_RETAIL_CCOMBATACTIONBASE_GETPACTIVESTRIKEEVENT_INLINE
inline const CCombatActionBase::CStrikeEvent* CCombatActionBase::GetPActiveStrikeEvent() const
{
    return std::for_each(CStrikeEventConstIterator(StrikeEvents.begin()._M_node), CStrikeEventConstIterator(StrikeEvents.end()._M_node),
        CGetActiveStrikeEventThatIsFirstToFinish(FramesRunning)).GetResult();
}
#endif
#endif
