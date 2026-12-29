// std::__unguarded_insertion_sort_aux(CDecalEntry* first, CDecalEntry* last, CDecalEntry*, CDecalEntryLess comp) -- unguarded linear insert of every ((long, long), CEngineTextureDecal) entry of [first, last)
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@U12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@00V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEE840, 161 bytes, `ret 8` (value-type pointer + empty comparator).
// Callees: malloc @ 0x00BFEA0E and the blend descriptors' __uninitialized_copy @ 0x005BAF28 (the inline vector copy
// constructor; size-code body of engine/CEngineTextureDecal_STLHelpers.h), __unguarded_linear_insert @ 0x00BEE320 (this chunk).
// Label: the manifest's "Std_Vector_PreallocAndCopy" is descriptive; caller: the decal map's sort (__final_insertion_sort
// inline). Element: see 0x00BEE320.
// Shape: STLport 4.6 loop `__unguarded_linear_insert(i, T(*i), comp)`: the by-value argument is copy-constructed in its
// outgoing slot (key words, OriginalTextureIndex, DecalID, the vector copy constructor inline); the copy's tag is homed
// in the dead comparator slot.
// Inline-budget: FABLE_FORCEINLINE on the pair copy and the decal copy (_DECAL_PAIR_INLINE, _INLINE_GENERATED_COPY) -- the by-value argument is built in place and Fable.exe holds no ??0CEngineTextureDecal(const&); with the decal switch alone the pair copy is called (OWN differs), with neither an extra ??0CEngineTextureDecal is written.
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
void __unguarded_linear_insert(RandomAccessIter last, T val, Compare comp);   // 0x00BEE320

template <class RandomAccessIter, class T, class Compare>
void __unguarded_insertion_sort_aux(RandomAccessIter first, RandomAccessIter last, T*, Compare comp)
{
    for (RandomAccessIter i = first; i != last; ++i)
        __unguarded_linear_insert(i, T(*i), comp);
}
}   // namespace std

template void std::__unguarded_insertion_sort_aux(CDecalEntry*, CDecalEntry*, CDecalEntry*, CDecalEntryLess);