// std::__partial_sort(CDecalEntry* first, CDecalEntry* middle, CDecalEntry* last, CDecalEntry*, CDecalEntryLess comp) -- heapify [first, middle), pop every smaller entry of [middle, last) into the heap, then sort the heap: the ((long, long), CEngineTextureDecal) decal table's partial sort
// Flags: /Gr
// Leaf: ??$__partial_sort@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@U12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@000V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BEF700, 249 bytes, __fastcall (first ecx, middle edx), `ret 0Ch` (last, the
//   value-type pointer, the empty comparator).
// Identity (probable): its callees are the landed decal-table heap trio -- __make_heap 0x00BEEE40 (pushed as comp, 0, 0),
//   __pop_heap 0x00BEEDA0 and sort_heap 0x00BEF350 -- over the 0x1C-byte pair<pair<long,long>, CEngineTextureDecal>
//   (stride `/ 0x1C` as the 0x24924925 multiply; lexicographic key compare); the body is STLport 4.6 _algo.c
//   __partial_sort verbatim. Catalog "Std_Make_Heap_ProcessPairs" is descriptive.
// Callees: __make_heap 0x00BEEE40, __pop_heap 0x00BEEDA0, sort_heap 0x00BEF350 (all __fastcall, out of line), malloc
//   0x00BFEA0E, __uninitialized_copy<const CCompositeBlendDesc*, CCompositeBlendDesc*> 0x005BAF28 (the by-value value's
//   inline vector copy; size-code noinline body homes its tag in the dead value-type slot).
// Inline-budget: FABLE_FORCEINLINE on the pair copy and the decal copy (_DECAL_PAIR_INLINE, _INLINE_GENERATED_COPY) -- the by-value argument is built in place; without them a copy constructor is called.
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // vector<CCompositeBlendDesc> copy 0x005BB346, 0x005BAA6B, 0x005BAF28 are size code
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26
#define FABLE_RETAIL_STLP_DECAL_PAIR_INLINE_PASS26
#include <new>
#include <stddef.h>
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"

typedef std::pair<long, long> CDecalKey;
typedef std::pair<CDecalKey, CEngineTextureDecal> CDecalEntry;   // 0x1c bytes

typedef CKeyPairCompareLess<CDecalKey, CEngineTextureDecal> CDecalEntryLess;

namespace std {
template <class RandomAccessIter, class Compare, class T, class Distance>
void __fastcall __make_heap(RandomAccessIter first, RandomAccessIter last, Compare comp, T*, Distance*);   // 0x00BEEE40
template <class RandomAccessIter, class T, class Compare, class Distance>
void __fastcall __pop_heap(RandomAccessIter first, RandomAccessIter last, RandomAccessIter result, T value,
                           Compare comp, Distance*);                                       // 0x00BEEDA0
template <class RandomAccessIter, class Compare>
void __fastcall sort_heap(RandomAccessIter first, RandomAccessIter last, Compare comp);    // 0x00BEF350

template <class RandomAccessIter, class Compare>
inline void make_heap(RandomAccessIter first, RandomAccessIter last, Compare comp)
{
    __make_heap(first, last, comp, (CDecalEntry*)0, (int*)0);
}

template <class RandomAccessIter, class T, class Compare>
void __fastcall __partial_sort(RandomAccessIter first, RandomAccessIter middle, RandomAccessIter last, T*, Compare comp)
{
    make_heap(first, middle, comp);
    for (RandomAccessIter i = middle; i < last; ++i)
        if (comp(*i, *first))
            __pop_heap(first, middle, i, T(*i), comp, (int*)0);
    sort_heap(first, middle, comp);
}
}   // namespace std

template void __fastcall std::__partial_sort(CDecalEntry*, CDecalEntry*, CDecalEntry*, CDecalEntry*, CDecalEntryLess);