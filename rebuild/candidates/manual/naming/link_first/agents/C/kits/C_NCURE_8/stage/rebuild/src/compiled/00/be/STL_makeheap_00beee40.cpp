// std::__make_heap(CDecalEntry* first, CDecalEntry* last, CDecalEntryLess comp, CDecalEntry*, int*) -- heapify the ((long, long), CEngineTextureDecal) entries: sift every parent down from the last one to the root
// Leaf: ??$__make_heap@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@U12@H@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@0V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@0PAH@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEEE40, 210 bytes, `ret 0Ch` (comparator, value-type and distance pointers).
// Callees: malloc @ 0x00BFEA0E and the blend descriptors' __uninitialized_copy @ 0x005BAF28 (the inline vector copy
// constructor; size-code body of engine/CEngineTextureDecal_STLHelpers.h), __adjust_heap @ 0x00BEEA00.
// Label: the manifest's "Std_Make_Heap_SiftDownDecals" is descriptive; this is the STLport heap build (partial_sort) of
// the CVectorMap<pair<long, long>, CEngineTextureDecal> entries. Element: see 0x00BEE320.
// Shape: STLport 4.6 __make_heap (`/ 0x1c` as the 0x92492493 multiply, `(len - 2) / 2` as cdq/sub/sar); the by-value
// element is copy-constructed in its outgoing slot with the vector copy constructor inline (its tag homed in the
// empty comparator's slot); first and len live in frame words.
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
template <class RandomAccessIter, class Distance, class T, class Compare>
void __adjust_heap(RandomAccessIter first, Distance holeIndex, Distance len, T value, Compare comp);   // 0x00BEEA00

template <class RandomAccessIter, class Compare, class T, class Distance>
void __make_heap(RandomAccessIter first, RandomAccessIter last, Compare comp, T*, Distance*)
{
    if (last - first < 2) return;
    Distance len = last - first;
    Distance parent = (len - 2) / 2;
    for (;;) {
        __adjust_heap(first, parent, len, T(*(first + parent)), comp);
        if (parent == 0) return;
        parent--;
    }
}
}   // namespace std

template void std::__make_heap(CDecalEntry*, CDecalEntry*, CDecalEntryLess, CDecalEntry*, int*);