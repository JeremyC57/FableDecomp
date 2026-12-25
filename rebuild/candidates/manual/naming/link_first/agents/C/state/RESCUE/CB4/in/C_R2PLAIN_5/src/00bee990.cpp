// std::sort_heap of std::pair<long, CCompositeSurfaceInfo >
// Leaf: ??$sort_heap@PAU?$pair@JVCCompositeSurfaceInfo@@@std@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@std@@YIXPAU?$pair@JVCCompositeSurfaceInfo@@@0@0V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEE990, length 100 bytes (+ int3 padding), `ret 4`.
// Identity: the catalog label `_Sort_heap<std::pair<long,unsigned long>*>` is propagated over the byte-identical
// Body: the shared template (stlport/fable_containers.h); element type of the callers in the same instantiation
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CCompositeSurfaceInfo.h"
typedef std::pair<long, CCompositeSurfaceInfo > SElement;
typedef CKeyPairCompareLess<long, CCompositeSurfaceInfo > SCompare;
template void __fastcall std::sort_heap(SElement*, SElement*, SCompare);
