// void std::__make_heap<std::pair<CSkeletalMorphs::CEntry, float>*, CIsSkeletalMorphLowerPriorityThan, std::pair<CSkeletalMorphs::CEntry, float>, int>(first, last, comp, value type, distance type) -- makes a heap of the weighted morphs: every parent sinks to its place, from the last one to the first
// Leaf: ??$__make_heap@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@VCIsSkeletalMorphLowerPriorityThan@@U12@H@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@0VCIsSkeletalMorphLowerPriorityThan@@0PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071FE70, 101 bytes, `ret 0Ch`. Callee: __adjust_heap 0x0071F650. Caller: __partial_sort 0x00721400.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its
//   landed callers and callees spell it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_CISSKELETALMORPHLOWERPRIORITYTHAN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"

template void __fastcall std::__make_heap(std::pair<CSkeletalMorphs::CEntry, float>*, std::pair<CSkeletalMorphs::CEntry, float>*, CIsSkeletalMorphLowerPriorityThan, std::pair<CSkeletalMorphs::CEntry, float>*, int*);
