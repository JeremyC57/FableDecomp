// void std::__push_heap<std::pair<CSkeletalMorphs::CEntry, float> *, int, std::pair<CSkeletalMorphs::CEntry, float>, CIsSkeletalMorphLowerPriorityThan>(std::pair<CSkeletalMorphs::CEntry, float> *, int, int, std::pair<CSkeletalMorphs::CEntry, float>, CIsSkeletalMorphLowerPriorityThan)
// Leaf: ??$__push_heap@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@HU12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@HHU10@VCIsSkeletalMorphLowerPriorityThan@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071ECF0, 108 bytes, `ret 0x14`.  No callees.
// Called by __adjust_heap @ 0x0071F650 (same instantiation).
// CSkeletalMorphs::CEntry (PDB, 8 bytes): CDefString MorphName +0, short Priority +4, bool
// SupressesLowerMorphs +6; the pair adds the float weight at +8.  The comparator is
// `a.first.Priority < b.first.Priority` (`cmp word ptr [parent+4],bx ; jge`, signed): the value's
// word at +4 is loaded once into ebx at entry and its whole dword is reused by the final drop.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the 12-byte pair by
// value and the empty comparator (4 + 12 + 4 = 0x14).  Element assignment is three dword moves
// (trivial operator=).
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its
//   landed callers and callees spell it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_CISSKELETALMORPHLOWERPRIORITYTHAN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSkeletalMorphs.h"

template void __fastcall std::__push_heap(std::pair<CSkeletalMorphs::CEntry, float>*, int, int, std::pair<CSkeletalMorphs::CEntry, float>, CIsSkeletalMorphLowerPriorityThan);
