// std::__unguarded_insertion_sort_aux(first, last, T*, comp) over pair<long, long>*
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@JJ@std@@U12@V?$CKeyPairCompareLess@JJ@@@std@@YIXPAU?$pair@JJ@0@00V?$CKeyPairCompareLess@JJ@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F85F1, 45 bytes, size TU (unaligned entry).
// Identity: called only by __final_insertion_sort 0x005FA07F. Twin of 0x005F85AB (pair<long, EHeroAbility>).
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x004E415D / 0x004DFD60.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
template void __fastcall std::__unguarded_insertion_sort_aux(std::pair<long,long>*, std::pair<long,long>*, std::pair<long,long>*, CKeyPairCompareLess<long,long>);
