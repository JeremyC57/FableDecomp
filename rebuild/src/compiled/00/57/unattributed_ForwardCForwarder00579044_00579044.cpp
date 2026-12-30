// std::__copy_ptrs<CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: hand the range to __copy with the random-access tag
// Leaf: ??$__copy_ptrs@PAUExperienceSpendInfo@CTCInventoryExperience@@PAU12@@std@@YIPAUExperienceSpendInfo@CTCInventoryExperience@@PAU12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579044, 21 bytes, __fastcall, `ret 8`; size-optimised unit, the tag temporary is homed at `[ebp+0Bh]`.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. Same body as the landed 0x00433D75; it calls __copy<CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*, int> 0x00578C50 (landed).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "engine/CTCInventoryExperience.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template CTCInventoryExperience::ExperienceSpendInfo* __fastcall std::__copy_ptrs<CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*>(CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*, const std::__false_type&);
