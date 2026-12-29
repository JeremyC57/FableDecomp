// void std::sort_heap<std::pair<CSkeletalMorphs::CEntry, float> *, CIsSkeletalMorphLowerPriorityThan>(std::pair<CSkeletalMorphs::CEntry, float> *, std::pair<CSkeletalMorphs::CEntry, float> *, CIsSkeletalMorphLowerPriorityThan)
// Leaf: ??$sort_heap@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@0VCIsSkeletalMorphLowerPriorityThan@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00720D30, length 169 bytes, `ret 4`.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its
//   landed callers and callees spell it.
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_CISSKELETALMORPHLOWERPRIORITYTHAN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"

template void __fastcall std::sort_heap(std::pair<CSkeletalMorphs::CEntry, float>*, std::pair<CSkeletalMorphs::CEntry, float>*, CIsSkeletalMorphLowerPriorityThan);
