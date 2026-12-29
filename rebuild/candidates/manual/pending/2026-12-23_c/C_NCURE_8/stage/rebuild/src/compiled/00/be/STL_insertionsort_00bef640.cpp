// std::__insertion_sort(CDecalEntry* first, CDecalEntry* last, CDecalEntryLess comp) -- insertion sort of the ((long, long), CEngineTextureDecal) entries: linear insert of each entry after the first
// Leaf: ??$__insertion_sort@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@0V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEF640, 181 bytes, `ret 4` (the empty comparator).
// Callees: malloc @ 0x00BFEA0E and the blend descriptors' __uninitialized_copy @ 0x005BAF28 (the inline vector copy
// constructor; size-code body of engine/CEngineTextureDecal_STLHelpers.h), __linear_insert @ 0x00BEF2B0 (this chunk).
// Label: the manifest's "std_make_heap_build_array" is propagated; caller: the decal map's sort (__final_insertion_sort
// inline). Element: see 0x00BEE320.
// Shape: STLport 4.6 __insertion_sort; the by-value T(*i) is copy-constructed in its outgoing slot (key words,
// OriginalTextureIndex, DecalID, the vector copy constructor inline, its tag homed in the comparator slot); first and
// last live in frame words.
// Inline-budget: FABLE_FORCEINLINE on the pair copy and the decal copy (_DECAL_PAIR_INLINE, _INLINE_GENERATED_COPY) -- the by-value argument is built in place; without them a copy constructor is called.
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
template <class RandomAccessIter, class T, class Compare>
void __linear_insert(RandomAccessIter first, RandomAccessIter last, T val, Compare comp);   // 0x00BEF2B0

template <class RandomAccessIter, class Compare>
void __insertion_sort(RandomAccessIter first, RandomAccessIter last, Compare comp)
{
    if (first == last) return;
    for (RandomAccessIter i = first + 1; i != last; ++i)
        __linear_insert(first, i, CDecalEntry(*i), comp);
}
}   // namespace std

template void std::__insertion_sort(CDecalEntry*, CDecalEntry*, CDecalEntryLess);