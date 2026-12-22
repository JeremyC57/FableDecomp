// std::distance<_Rb_tree_iterator<pair<const CCharString, EGameAction> > >(first, last) -- STLport 4.6 _iterator_base.h
// Leaf: ??$distance@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@2@@std@@@std@@YAHABU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@2@@0@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00475C3B; size-optimised TU, __cdecl.
// Identity: counts _Rb_global<bool>::_M_increment 0x004292C0 steps; called only by the tree's erase(const key_type&) 0x00475BF6.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)

enum EGameAction { EGameAction_Force32 = 0x7fffffff };

namespace std {
typedef _Rb_tree_iterator<pair<const CCharString, EGameAction>, _Nonconst_traits<pair<const CCharString, EGameAction> > > _GameActionIterator;

// The input-iterator loop of STLport's __distance, expanded here (the two landed bodies of other iterators keep __distance out of line).
template <class _InputIterator> ptrdiff_t __cdecl distance(const _InputIterator& __first, const _InputIterator& __last)
{
    ptrdiff_t __n = 0;
    _InputIterator __it(__first);
    while (__it != __last) {
        ++__it;
        ++__n;
    }
    return __n;
}
template ptrdiff_t __cdecl distance<_GameActionIterator>(const _GameActionIterator&, const _GameActionIterator&);
}
