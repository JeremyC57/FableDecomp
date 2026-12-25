// std::__push_heap of std::pair<long, EHeroAbility >
// Leaf: ??$__push_heap@PAU?$pair@JW4EHeroAbility@@@std@@HU12@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@HHU10@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@Z
// Flags: /Gr
// Retail: Fable.exe @ 0x005F7D85, 62 bytes, size-optimised region (unaligned, `jmp` into the loop test).
// Body: the shared template (stlport/fable_containers.h); element type of the callers in the same instantiation
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
enum EHeroAbility { HERO_ABILITY_NONE };
typedef std::pair<long, EHeroAbility > SElement;
typedef CKeyPairCompareLess<long, EHeroAbility > SCompare;
template void __fastcall std::__push_heap(SElement*, int, int, SElement, SCompare);
