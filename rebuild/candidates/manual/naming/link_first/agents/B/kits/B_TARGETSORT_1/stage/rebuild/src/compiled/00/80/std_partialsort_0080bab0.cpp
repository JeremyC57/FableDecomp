// std::__partial_sort(NPlayerTargeting::CTargetPoint* first, NPlayerTargeting::CTargetPoint* middle, NPlayerTargeting::CTargetPoint* last, CTargetPoint*, CThingCompare_BestForTargeting2 comp) -- STLport partial sort of the player-targeting points: heapify [first, middle), pop every later point the best-for-targeting comparator prefers into the heap, then sort the heap
// Leaf: ??$__partial_sort@PAVCTargetPoint@NPlayerTargeting@@V12@VCThingCompare_BestForTargeting2@@@std@@YIXPAVCTargetPoint@NPlayerTargeting@@000VCThingCompare_BestForTargeting2@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080BAB0, 504 bytes, /Gr `__fastcall` (first ecx, middle edx; last, the
//   value-type pointer and the 52-byte comparator by value on the stack, `ret 3Ch`).
// Identity: the CTargetPoint / CThingCompare_BestForTargeting2 instantiation of this TU (its callees are the landed
//   __pop_heap 0x0080B210 and sort_heap 0x0080B9F0 of the same pair); the catalog's "std_introsort_TargetPointMain" is
//   descriptive.
// Callees: make_heap(first, last, comp) 0x0080B810, CThingCompare_BestForTargeting2::operator() 0x008098B0 (out of line
//   here), __pop_heap(first, last, result, val, comp, int*) 0x0080B210 (landed), sort_heap 0x0080B9F0 (landed),
//   CBaseIntelligentPointer ctor / GetPItem / SetPItem 0x00A01B10 / 0x00A01B50 / 0x00A01B90; vtable 0x01238C6C.
// Shape: STLport `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first))
//   __pop_heap(first, middle, i, _Tp(*i), comp, (int*)0); sort_heap(first, middle, comp);` -- VC7.1 turns the loop into
//   a trip count ((last - middle - 1) / 28 + 1, kept in the dead `last` slot); each by-value comparator is copied
//   memberwise (Hero cached in esi), the target point copy-constructed in its argument slot.
//   The comparator's body 0x008098B0 stands in the same source: VC7.1 then knows that the call leaves the by-value comparator alone and
//   keeps comp.Hero in esi across it.
// TU: Option S thin row: the unit of 0x008098B0 holds this function after the comparator, as in retail's tc_targeting_player.obj; without that body in sight it differs (504 bytes both).
#include "../src/compiled/00/80/CThingCompareBestForTargeting2_operator_008098b0.cpp"
