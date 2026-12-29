// std::__unguarded_partition(CThing** first, CThing** last, CThing* pivot, CThingCompare_BestForTargeting2 comp) -- the introsort partition step of the targeting candidate sort: advance first past candidates ranked above the pivot, retreat last past those ranked below, swap, repeat
// Leaf: ??$__unguarded_partition@PAPAVCThing@@PAV1@VCThingCompare_BestForTargeting2@@@std@@YIPAPAVCThing@@PAPAV1@0PAV1@VCThingCompare_BestForTargeting2@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F9FF0, 231 bytes (`ret 38h` + int3 padding).
// Callees: CThingCompare_BestForTargeting2::GetThingCompareMultiplier @ 0x007F9E70, CThing::GetPos @ 0x004C73D0,
//   CVectorCompare_BestForTargeting::GetCompareValueForPoint @ 0x007F9660 (the comparator inlined, twice).
// Shape: SGI `while (true) { while (comp(*first, pivot)) ++first; --last; while (comp(pivot, *last)) --last;
//   if (!(first < last)) return first; iter_swap(first, last); ++first; }`.
// Family: the SGI algorithm instantiations over CThing** with CThingCompare_BestForTargeting2 (/Gr TU: every free
//   template function is `__fastcall`, first in ecx, the second argument in edx, the rest and the 52-byte comparator by
//   value on the stack). The comparator and its functions come from engine/CThingCompare_BestForTargeting2.h, the template from the shared STLport header.
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGCOMPARE_BESTFORTARGETING2_BODIES
#define FABLE_RETAIL_TARGETING_THING_POINTER_ORDER
#define FABLE_RETAIL_TARGETING_THING_POINTER_ORDER_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "engine/CThingCompare_BestForTargeting2.h"
template CThing** __fastcall std::__unguarded_partition<CThing**, CThing*, CThingCompare_BestForTargeting2>(CThing**, CThing**, CThing*, CThingCompare_BestForTargeting2);
