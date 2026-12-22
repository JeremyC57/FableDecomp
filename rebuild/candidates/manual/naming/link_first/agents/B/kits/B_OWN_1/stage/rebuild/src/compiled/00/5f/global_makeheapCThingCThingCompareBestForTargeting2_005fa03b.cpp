// std::__final_insertion_sort(first, last, comp) over pair<long, EHeroAbility>*
// Leaf: ??$__final_insertion_sort@PAU?$pair@JW4EHeroAbility@@@std@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@0V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FA03B, 68 bytes, size TU (unaligned entry).
// Identity: its only caller is the landed std::sort 0x005FA3DD of this element. Callees: __insertion_sort 0x005F9CDE (twice), __unguarded_insertion_sort_aux 0x005F85AB.
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x004E415D / 0x004DFD60.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#include "engine/EHeroAbility.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
template void __fastcall std::__final_insertion_sort(std::pair<long,EHeroAbility>*, std::pair<long,EHeroAbility>*, CKeyPairCompareLess<long,EHeroAbility>);
