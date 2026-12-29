// std::__partial_sort(first, middle, last, value type tag, comparator) on std::pair<CSkeletalMorphs::CEntry, float> with CIsSkeletalMorphLowerPriorityThan -- a heap of [first, middle), the smaller elements behind it exchanged in, then the heap sorted
// Leaf: ??$__partial_sort@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@U12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@000VCIsSkeletalMorphLowerPriorityThan@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00721400, 158 bytes, `ret 0Ch`.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its
//   landed callers and callees spell it.
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_CISSKELETALMORPHLOWERPRIORITYTHAN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"

template void __fastcall std::__partial_sort(std::pair<CSkeletalMorphs::CEntry, float>*, std::pair<CSkeletalMorphs::CEntry, float>*, std::pair<CSkeletalMorphs::CEntry, float>*, std::pair<CSkeletalMorphs::CEntry, float>*, CIsSkeletalMorphLowerPriorityThan);
