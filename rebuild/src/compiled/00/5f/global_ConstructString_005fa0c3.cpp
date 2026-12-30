// std::partial_sort(pair<long, EHeroAbility>* first, middle, last, CKeyPairCompareLess<long, EHeroAbility> comp) -- STLport 4.6: calls __partial_sort 0x005F9D4E
// Leaf: ??$partial_sort@PAU?$pair@JW4EHeroAbility@@@std@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@00V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FA0C3, `__fastcall`; size-optimised TU. A step of std::sort over the pairs of a CVectorMap.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, EHeroAbility> SElement;
template void std::partial_sort(SElement*, SElement*, SElement*, CKeyPairCompareLess<long, EHeroAbility>);
