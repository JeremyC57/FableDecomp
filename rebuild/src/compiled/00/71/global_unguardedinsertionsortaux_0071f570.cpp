// std::__unguarded_insertion_sort_aux(first, last, value type tag, comparator) on std::pair<CSkeletalMorphs::CEntry, float> with CIsSkeletalMorphLowerPriorityThan -- every element of the range goes to its place by __unguarded_linear_insert
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@U12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@00VCIsSkeletalMorphLowerPriorityThan@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071F570, 101 bytes (112 with padding), `ret 8`.  No callees.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its
//   landed callers and callees spell it.
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_CISSKELETALMORPHLOWERPRIORITYTHAN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"

template void __fastcall std::__unguarded_insertion_sort_aux(std::pair<CSkeletalMorphs::CEntry, float>*, std::pair<CSkeletalMorphs::CEntry, float>*, std::pair<CSkeletalMorphs::CEntry, float>*, CIsSkeletalMorphLowerPriorityThan);
