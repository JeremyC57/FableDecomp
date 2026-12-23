// std::__push_heap(std::pair<std::pair<long, long>, CEngineTextureDecal>*, int, int, .., CKeyPairCompareLess<..>) -- STLport 4.6 _heap.c, explicit instantiation of the shared template
// Flags: /Gr
// Leaf: ??$__push_heap@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@HU12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@HHU10@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BEE420, 179 bytes, `ret 24h` (top + 28-byte pair + the empty comparator). Caller: __adjust_heap 0x00BEEA00.
// Callees: vector<CCompositeBlendDesc>::operator= 0x006CADE0, free 0x00BFEA14.
// Shape: the body of vector::operator= has to be in view (FABLE_RETAIL_STLP_VECTOR_C, the setting of its home row 0x006CADE0). VC7.1 then sees that the call does
// not keep the address of the by-value element, and holds key.first in ebp over the loop as retail does. With the operator only declared the row has 185 bytes.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "engine/CEngineTextureDecal.h"
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"
typedef std::pair<std::pair<long, long>, CEngineTextureDecal> Element;
template void std::__push_heap(Element*, int, int, Element, CKeyPairCompareLess<std::pair<long, long>, CEngineTextureDecal>);
