// std::__introsort_loop(CThing** first, CThing** last, CThing**, int depth_limit, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- STLport introsort recursion of the take-cover candidate sort: median-of-three partition until 16 elements remain, partial (heap) sort when the depth budget runs out
// Leaf: ??$__introsort_loop@PAPAVCThing@@PAV1@HVCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xb1a95475@@@std@@YIXPAPAVCThing@@00HVCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xb1a95475@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097B4E0, 258 bytes (+ int3 padding to 272), __fastcall (/Gr algorithm TU: first in ecx,
//   last in edx; the _Tp* tag, the depth limit and the 16-byte comparator on the stack), `ret 18h`.
// Instantiation: std::sort<CThing**, CThingCompare_InDirectionOfAndNearestToHeuristicBitch> of
//   CAIStateGroup_CreatureTakeCover::ProcessCoverThingList (0x0097AAE0 -> sort 0x0097B660 (landed) -> here);
//   called by that sort (0x0097B6AA) and recursively by itself (0x0097B598). The catalog "std_sort_QuickSort" is
//   descriptive.
// Callees: __median(a, b, c, comp) @ 0x0097AD10 (out of line in this TU, returns a reference), __unguarded_partition
//   @ 0x0097AE60 (landed), __partial_sort(first, middle, last, _Tp*, comp) @ 0x0097B320 (landed; STLport's partial_sort
//   inlined around it), itself.
// Shape: STLport 4.x `__introsort_loop` verbatim. The comparator (two C2DVectors with user copy constructors, so it is built dword by dword in the
//   argument area) is copied for each callee; the `sub esp,10h` both arms begin with is hoisted above the `depth_limit == 0` test; the partition's
//   comparator is built before the median's (right-to-left argument evaluation).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x0097AAE0 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureTakeCover_ProcessCoverThingList_0097aae0.cpp"
