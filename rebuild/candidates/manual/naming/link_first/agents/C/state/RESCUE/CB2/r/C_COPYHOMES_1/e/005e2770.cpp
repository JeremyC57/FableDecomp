// std::__linear_insert(pair<unsigned long, CAnimationEntry>* first, pair<unsigned long, CAnimationEntry>* last, pair<unsigned long, CAnimationEntry> val, CKeyPairCompareLess<unsigned long, CAnimationEntry> comp) -- STLport insertion-sort step for the CRC-keyed animation entries: a new minimum shifts the whole prefix up one slot, anything else goes through the unguarded insert
// Leaf: ??$__linear_insert@PAU?$pair@KVCAnimationEntry@@@std@@U12@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0U10@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E2770, 121 bytes (+ padding to 128), `ret 18h` (__fastcall /Gr algorithm TU: first in ecx ->
//   esi, last in edx, the 20-byte val by value and the empty comparator on the stack).
// Callees: 0x005E0E70 __copy_backward (landed; tagged form), 0x005E0E20 pair<unsigned long, CAnimationEntry>::operator=
//   (landed), 0x005E10B0 __unguarded_linear_insert (same instantiation), the component map's virtual slot 1.
// Instantiation: the CVectorMap<unsigned long, CAnimationEntry> (CAnimationSet::Anims) sort of the animation TU
//   (called by __insertion_sort 0x005E2E50).
// Shape: STLport `if (comp(val, *first)) { copy_backward(first, last, last + 1); *first = val; } else
//   __unguarded_linear_insert(last, val, comp);` -- copy_backward is inlined down to the tagged
//   `__copy_backward(first, last, last + 1, random_access_iterator_tag(), (int*)0)` call, its empty tag temporary homed in
//   the dead comparator slot (`lea eax,[esp+20h]`); the by-value val's counted pointer is released once at the join.
// Label correction: catalogued as `std_MoveElement_Pair`; the body is STLport `__linear_insert`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY     // ~CAnimationEntry as its home 0x00450BBA
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> SAnimationEntryPair;   // 0x14 bytes: CRC key + entry
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> TAnimationEntryLess;

namespace std {
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
_BidirectionalIter __fastcall __copy_backward(_RandomAccessIter first, _RandomAccessIter last, _BidirectionalIter result,
                                              const random_access_iterator_tag&, _Distance*);   // 0x005E0E70
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __unguarded_linear_insert(_RandomAccessIter last, _Tp val, _Compare comp);   // 0x005E10B0
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __linear_insert(_RandomAccessIter first, _RandomAccessIter last, _Tp val, _Compare comp)
{
    if (comp(val, *first)) {
        __copy_backward(first, last, last + 1, random_access_iterator_tag(), (int*)0);   // copy_backward
        *first = val;
    }
    else
        __unguarded_linear_insert(last, val, comp);
}
template void __fastcall __linear_insert(SAnimationEntryPair*, SAnimationEntryPair*, SAnimationEntryPair, TAnimationEntryLess);
}
