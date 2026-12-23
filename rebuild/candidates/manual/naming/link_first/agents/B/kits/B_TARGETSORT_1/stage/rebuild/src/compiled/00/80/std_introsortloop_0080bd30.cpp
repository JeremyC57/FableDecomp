// std::__introsort_loop(NPlayerTargeting::CTargetPoint* first, NPlayerTargeting::CTargetPoint* last, CTargetPoint*, int depth_limit, CThingCompare_BestForTargeting2 comp) -- STLport introsort recursion of the player-targeting points: partition around the median of three, recurse on the right part, loop on the left; partial_sort fallback when the depth runs out
// Leaf: ??$__introsort_loop@PAVCTargetPoint@NPlayerTargeting@@V12@HVCThingCompare_BestForTargeting2@@@std@@YIXPAVCTargetPoint@NPlayerTargeting@@00HVCThingCompare_BestForTargeting2@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080BD30, 736 bytes, /Gr `__fastcall` (first ecx, last edx; the value-type
//   pointer, the depth limit and the 52-byte comparator by value on the stack, `ret 3Ch`).
// Identity: the CTargetPoint / CThingCompare_BestForTargeting2 instantiation (callers: the sort front end 0x0080C020
//   and itself); the catalog's "std_introsort_TargetPointHeapsort" is descriptive.
// Callees: CThingCompare_BestForTargeting2::operator() 0x008098B0 , __unguarded_partition
//   0x0080A1B0, the implicit comparator copy constructor 0x007F9730, partial_sort 0x0080BCB0 (landed), itself,
//   CBaseIntelligentPointer ctor / GetPItem / SetPItem 0x00A01B10 / 0x00A01B50 / 0x00A01B90.
// Shape: STLport `while (last - first > __stl_threshold) { if (depth_limit == 0) { partial_sort(first, last, last,
//   comp); return; } --depth_limit; cut = __unguarded_partition(first, last, _Tp(__median(*first, *(first + (last -
//   first) / 2), *(last - 1), comp)), comp); __introsort_loop(cut, last, (_Tp*)0, depth_limit, comp); last = cut; }`
//   -- __median is inlined here (its by-value comparator copied into a local), the other comparator copies are
//   memberwise except the partial_sort one, which calls the out-of-line implicit copy constructor.
//   The comparator's body 0x008098B0 stands in the same source: VC7.1 then knows that the call leaves the by-value comparator alone and
//   keeps comp.Hero in esi across it.
// TU: Option S thin row: the unit of 0x008098B0 holds this function after the comparator, as in retail's tc_targeting_player.obj.
#include "../src/compiled/00/80/CThingCompareBestForTargeting2_operator_008098b0.cpp"
