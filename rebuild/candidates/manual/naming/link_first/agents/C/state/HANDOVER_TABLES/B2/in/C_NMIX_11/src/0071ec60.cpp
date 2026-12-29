// void std::__unguarded_linear_insert<std::pair<CSkeletalMorphs::CEntry, float> *, std::pair<CSkeletalMorphs::CEntry, float>, CIsSkeletalMorphLowerPriorityThan>(std::pair<CSkeletalMorphs::CEntry, float> *, std::pair<CSkeletalMorphs::CEntry, float>, CIsSkeletalMorphLowerPriorityThan)
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@U12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@U10@VCIsSkeletalMorphLowerPriorityThan@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071EC60, 66 bytes, `ret 10h`.  No callees.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its
//   landed callers and callees spell it.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_CISSKELETALMORPHLOWERPRIORITYTHAN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"

template void __fastcall std::__unguarded_linear_insert(std::pair<CSkeletalMorphs::CEntry, float>*, std::pair<CSkeletalMorphs::CEntry, float>, CIsSkeletalMorphLowerPriorityThan);
