// std::__uninitialized_copy(CDecalEntry* first, CDecalEntry* last, CDecalEntry* result, const __false_type&) -- placement-copy each ((long, long), CEngineTextureDecal) entry of [first, last) to result, return the advanced result
// Leaf: ??$__uninitialized_copy@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@PAU12@@std@@YIPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@PAU10@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEE660, 167 bytes, `ret 8` (result + the tag reference).
// Callees: malloc @ 0x00BFEA0E and the blend descriptors' __uninitialized_copy @ 0x005BAF28 (the inline vector copy
// constructor; size-code body of engine/CEngineTextureDecal_STLHelpers.h).
// Label: the manifest's "CArray_CopyConstruct" is descriptive; caller: the decal vector's _M_insert_overflow
// @ 0x00BEF830 (this chunk). Element: see 0x00BEE320.
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)`: null-checked placement copy (key
// words, OriginalTextureIndex, DecalID, then the vector copy constructor inline: three zero stores, malloc(n * 16) when
// n != 0, start/finish/end-of-storage, the POD-less element copy); `cur` lives in the result slot, which also homes the
// copy's `__false_type()` tag.
// Inline-budget: FABLE_FORCEINLINE on _Construct, the pair copy and the decal copy (the three switches _DECAL_CONSTRUCT_INLINE, _DECAL_PAIR_INLINE, _INLINE_GENERATED_COPY) -- the loop expands all three; without any one of them it calls that copy.
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // vector<CCompositeBlendDesc> copy 0x005BB346, 0x005BAA6B, 0x005BAF28 are size code
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26
#define FABLE_RETAIL_STLP_DECAL_PAIR_INLINE_PASS26
#define FABLE_RETAIL_STLP_DECAL_CONSTRUCT_INLINE_PASS26
#include <new>
#include <stddef.h>
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"

typedef std::pair<long, long> CDecalKey;
typedef std::pair<CDecalKey, CEngineTextureDecal> CDecalEntry;   // 0x1c bytes

typedef CKeyPairCompareLess<CDecalKey, CEngineTextureDecal> CDecalEntryLess;

template CDecalEntry* std::__uninitialized_copy(CDecalEntry*, CDecalEntry*, CDecalEntry*, const std::__false_type&);