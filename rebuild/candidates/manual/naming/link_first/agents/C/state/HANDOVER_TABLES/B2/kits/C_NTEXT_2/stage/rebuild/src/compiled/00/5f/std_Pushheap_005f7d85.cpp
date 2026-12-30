// std::__push_heap(pair<long, EHeroAbility>* first, int hole, int top, pair<long, EHeroAbility> value, CKeyPairCompareLess<long, EHeroAbility> comp) -- STLport 4.6
// Leaf: ??$__push_heap@PAU?$pair@JW4EHeroAbility@@@std@@HU12@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@HHU10@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F7D85, 62 bytes, `__fastcall`; size-optimised TU.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, EHeroAbility> SElement;
typedef CKeyPairCompareLess<long, EHeroAbility> SCompare;
template void std::__push_heap(SElement*, int, int, SElement, SCompare);
