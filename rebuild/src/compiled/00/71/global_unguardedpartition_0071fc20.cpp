// std::__unguarded_partition(first, last, pivot, comparator) on std::pair<CSkeletalMorphs::CEntry, float> with CIsSkeletalMorphLowerPriorityThan -- swaps from both ends round the pivot; the place where the ends meet is returned
// Leaf: ??$__unguarded_partition@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@U12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@PAU10@0U10@VCIsSkeletalMorphLowerPriorityThan@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071FC20, 127 bytes, `ret 10h`.  No callees.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its
//   landed callers and callees spell it.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_CISSKELETALMORPHLOWERPRIORITYTHAN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"

template std::pair<CSkeletalMorphs::CEntry, float>* __fastcall std::__unguarded_partition(std::pair<CSkeletalMorphs::CEntry, float>*, std::pair<CSkeletalMorphs::CEntry, float>*, std::pair<CSkeletalMorphs::CEntry, float>, CIsSkeletalMorphLowerPriorityThan);
