// std::__adjust_heap -- restore the heap of texture-decal entries.
// Retail: 0x00beea00,266 bytes,fastcall template.
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@HU12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@HHU10@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z
// The body of vector::operator= is in view (FABLE_RETAIL_STLP_VECTOR_C): with the declaration only, this object holds a used 185-byte copy of __push_heap in place of retail's 179 bytes (0x00BEE420).
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "engine/CEngineTextureDecal.h"
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"
template void std::__adjust_heap(std::pair<std::pair<long,long>,CEngineTextureDecal>*,int,int,
 std::pair<std::pair<long,long>,CEngineTextureDecal>,CKeyPairCompareLess<std::pair<long,long>,CEngineTextureDecal>);
