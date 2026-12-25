// std::__insertion_sort(pair<unsigned long, CAnimationEntry>* first, pair<unsigned long, CAnimationEntry>* last, CKeyPairCompareLess<unsigned long, CAnimationEntry> comp) -- STLport insertion sort of the CRC-keyed animation entries: every element after the first goes through the out-of-line __linear_insert(first, i, *i, comp)
// Leaf: ??$__insertion_sort@PAU?$pair@KVCAnimationEntry@@@std@@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E2E50, 92 bytes (+ padding to 96), `ret 4` (__fastcall /Gr algorithm TU: first in ecx ->
//   ebp, last in edx -> ebx, the empty comparator on the stack, re-read from its slot every pass).
// Callees: 0x005E2770 __linear_insert (same instantiation).
// Instantiation: the CVectorMap<unsigned long, CAnimationEntry> (CAnimationSet::Anims) sort of the animation TU.
// Shape: STLport `if (first == last) return; for (i = first + 1; i != last; ++i) __linear_insert(first, i, *i, comp);`
//   -- the by-value `*i` is built in the argument area by the pair's explicit copy ctor (key, then the entry's implicit
//   memberwise copy: three dwords and the counted pointer's add-ref copy), the source fields read through a second
//   induction pointer at +0x0c (`lea esi,[edi+0Ch]`); same template as the landed __insertion_sort 0x005E2E00.
// Label correction: catalogued as `std_HeapInitCopyPairs`; the body is STLport `__insertion_sort`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY     // ~CAnimationEntry as its home 0x00450BBA
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> SAnimationEntryPair;   // 0x14 bytes: CRC key + entry
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> TAnimationEntryLess;

namespace std {
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __linear_insert(_RandomAccessIter first, _RandomAccessIter last, _Tp val, _Compare comp);   // 0x005E2770
template <class _RandomAccessIter, class _Compare>
void __fastcall __insertion_sort(_RandomAccessIter first, _RandomAccessIter last, _Compare comp)
{
    if (first == last)
        return;
    for (_RandomAccessIter i = first + 1; i != last; ++i)
        __linear_insert(first, i, SAnimationEntryPair(*i), comp);
}
template void __fastcall __insertion_sort(SAnimationEntryPair*, SAnimationEntryPair*, TAnimationEntryLess);
}
