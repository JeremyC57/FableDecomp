// std::__unguarded_insertion_sort_aux(first, last, T*, comp) over pair<long, EHeroAbility>*
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@JW4EHeroAbility@@@std@@U12@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@00V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F85AB, 45 bytes, size TU (unaligned entry).
// Identity: called only by __final_insertion_sort 0x005FA03B; calls the landed __unguarded_linear_insert 0x005F7CD0 of this element. Twin of 0x005F85F1 (pair<long, long>).
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x004E415D / 0x004DFD60.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#include "engine/EHeroAbility.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
template void __fastcall std::__unguarded_insertion_sort_aux(std::pair<long,EHeroAbility>*, std::pair<long,EHeroAbility>*, std::pair<long,EHeroAbility>*, CKeyPairCompareLess<long,EHeroAbility>);
