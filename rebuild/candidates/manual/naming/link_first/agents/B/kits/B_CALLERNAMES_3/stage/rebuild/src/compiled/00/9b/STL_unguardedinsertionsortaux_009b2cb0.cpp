// std::__unguarded_insertion_sort_aux(pair<unsigned long, CDefClassBase::CSubDefInfo>* first, pair<unsigned long, CDefClassBase::CSubDefInfo>* last, pair<unsigned long, CDefClassBase::CSubDefInfo>*, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> comp) -- STLport final unguarded insertion sort over 12-byte map entries
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@U12@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@00V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009B2CB0, 103 bytes, `ret 8`: `__fastcall` (/Gr algorithm TU: first in ecx, last in
// edx, the value-type tag pointer and the empty comparator on the stack). Catalog name "_Copy_impl<CNavigationPosition*,...>"
// is a propagated Dinkumware label and wrong. Callers: 0x009B3887, 0x009B6865 (__final_insertion_sort front ends).
// Element: pair<unsigned long, 8-byte value> (CVectorMap entry; the 12-byte __unguarded_linear_insert is landed at 0x009B1A30).
// Shape: STLport 4.6 verbatim; with the inner insert expanded, the value's third word and `last` spill to the frame
// (sub esp,10h) because only ebx/edi stay free for the key and the second word.
namespace std {
template <class _T1, class _T2> struct pair {
    _T1 first;                                  // +0x00
    _T2 second;                                 // +0x04
    pair() : first(_T1()), second(_T2()) {}
    pair(const _T1& __a, const _T2& __b) : first(__a), second(__b) {}
    pair(const pair<_T1, _T2>& __o) : first(__o.first), second(__o.second) {}
};

template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __unguarded_linear_insert(_RandomAccessIter __last, _Tp __val, _Compare __comp)
{
    _RandomAccessIter __next = __last;
    --__next;
    while (__comp(__val, *__next)) {
        *__last = *__next;
        __last = __next;
        --__next;
    }
    *__last = __val;
}

template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __unguarded_insertion_sort_aux(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Compare __comp)
{
    for (_RandomAccessIter __i = __first; __i != __last; ++__i)
        __unguarded_linear_insert(__i, _Tp(*__i), __comp);
}
}

#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"   // CDefClassBase::CSubDefInfo, 8 bytes

template <class K, class V> class CKeyPairCompareLess { public:
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};

typedef std::pair<unsigned long, CDefClassBase::CSubDefInfo> SEntry12;
template void __fastcall std::__unguarded_insertion_sort_aux<SEntry12*, SEntry12, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >(
    SEntry12* __first, SEntry12* __last, SEntry12*, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> __comp);