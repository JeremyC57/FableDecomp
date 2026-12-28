// std::__adjust_heap -- restore the heap of texture-decal entries.
// Retail: 0x00beea00,266 bytes,fastcall template.
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@HU12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@HHU10@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z
// Inline-budget: noinline on the blend vector copy (_STLP_BLEND_VECTOR_COPY_CALLED) -- retail calls 0x005BB346 here; without it the visible size body is expanded and the bytes differ.
#define FABLE_RETAIL_STLP_VECTOR_C   // operator
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // vector<CCompositeBlendDesc> copy 0x005BB346, 0x005BAA6B, 0x005BAF28 are size code
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_CALLED   // the element copies call 0x005BB346
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"
template void std::__adjust_heap(std::pair<std::pair<long,long>,CEngineTextureDecal>*,int,int,
 std::pair<std::pair<long,long>,CEngineTextureDecal>,CKeyPairCompareLess<std::pair<long,long>,CEngineTextureDecal>);