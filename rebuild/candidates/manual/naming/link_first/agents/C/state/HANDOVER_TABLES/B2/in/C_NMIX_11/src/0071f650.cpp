// void std::__adjust_heap<std::pair<CSkeletalMorphs::CEntry, float> *, int, std::pair<CSkeletalMorphs::CEntry, float>, CIsSkeletalMorphLowerPriorityThan>(std::pair<CSkeletalMorphs::CEntry, float> *, int, int, std::pair<CSkeletalMorphs::CEntry, float>, CIsSkeletalMorphLowerPriorityThan)
// Leaf: ??$__adjust_heap@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@HU12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@HHU10@VCIsSkeletalMorphLowerPriorityThan@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071F650, 152 bytes.
// Callee: 0x0071ECF0 __push_heap (same instantiation).  Link-time __fastcall: first in ecx, hole in
// edx, then bottom, the 12-byte pair by value and the 4-byte comparator; `ret 0x14`.
// CSkeletalMorphs::CEntry (PDB, 8 bytes): CDefString MorphName +0, short Priority +4, bool
// SupressesLowerMorphs +6; the pair adds the float weight at +8.  The comparator is
// `a.first.Priority < b.first.Priority` (signed word compare).  Element assignment is a 3-dword block
// copy (trivial operator=), while the by-value pair is built in the __push_heap slot word by word
// through `mov eax,esp`: the copy constructor is user-provided (modelled on the pair).
// Shape: STLport `__adjust_heap`; the bottom case reuses idx (`first[idx - 1]`).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its
//   landed callers and callees spell it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#define FABLE_RETAIL_CISSKELETALMORPHLOWERPRIORITYTHAN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"

template void __fastcall std::__adjust_heap(std::pair<CSkeletalMorphs::CEntry, float>*, int, int, std::pair<CSkeletalMorphs::CEntry, float>, CIsSkeletalMorphLowerPriorityThan);
