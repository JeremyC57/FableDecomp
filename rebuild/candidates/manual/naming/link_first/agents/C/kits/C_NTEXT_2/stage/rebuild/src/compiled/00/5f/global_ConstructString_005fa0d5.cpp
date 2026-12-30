// std::partial_sort(pair<long, long>* first, middle, last, CKeyPairCompareLess<long, long> comp) -- STLport 4.6: calls __partial_sort 0x005F9DA3
// Leaf: ??$partial_sort@PAU?$pair@JJ@std@@V?$CKeyPairCompareLess@JJ@@@std@@YIXPAU?$pair@JJ@0@00V?$CKeyPairCompareLess@JJ@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FA0D5, `__fastcall`; size-optimised TU. A step of std::sort over the pairs of a CVectorMap.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, long> SElement;
template void std::partial_sort(SElement*, SElement*, SElement*, CKeyPairCompareLess<long, long>);
