// std::__introsort_loop(CDecalEntry* first, CDecalEntry* last, CDecalEntry*, int depth_limit, CDecalEntryLess comp) -- introsort of the ((long, long), CEngineTextureDecal) entries down to 16-element runs: median-of-three partition, recurse on the right part, heap-sort fallback when the depth budget runs out
// Leaf: ??$__introsort_loop@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@U12@HV?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@00HV?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEFA20, 405 bytes, `ret 0Ch` (value-type pointer, depth limit, comparator).
// Callees: __unguarded_partition @ 0x00BEEC60 (landed), __partial_sort @ 0x00BEF700, malloc @ 0x00BFEA0E and the blend
// descriptors' __uninitialized_copy @ 0x005BAF28 (the pivot's inline vector copy constructor; its body is in
// view through fable_containers.h), itself.
// Label: the manifest's "std_make_heap_build_loop" is propagated. The name is bound by the landed caller 0x00BEFC20
// (reloc_bindings: ??$__introsort_loop@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@U12@HV?$CKeyPairCompareLess@...);
// the twin over the CCompositeSurfaceInfo map is 0x00BEF1D0 (landed). Element: see 0x00BEE320.
// Shape: STLport 4.6 __introsort_loop (__stl_threshold 16, the 28-byte distance via the 0x92492493 reciprocal);
// __median and partial_sort inline; the pivot T(...) is copy-constructed in its outgoing slot.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"

typedef std::pair<long, long> CDecalKey;
typedef std::pair<CDecalKey, CEngineTextureDecal> CDecalEntry;   // 0x1c bytes
typedef CKeyPairCompareLess<CDecalKey, CEngineTextureDecal> CDecalEntryLess;

template void std::__introsort_loop(CDecalEntry*, CDecalEntry*, CDecalEntry*, int, CDecalEntryLess);
