// std::__introsort_loop(CThing** first, CThing** last, CThing**, int depth_limit, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- STLport introsort recursion of the advance-in-cover candidate sort: median-of-three partition until 16 elements remain, partial (heap) sort when the depth budget runs out
// Leaf: ??$__introsort_loop@PAPAVCThing@@PAV1@HVCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x06ee0713@@@std@@YIXPAPAVCThing@@00HVCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x06ee0713@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00979760, 258 bytes (+ int3 padding to 272), __fastcall (/Gr algorithm TU: first in ecx,
//   last in edx; the _Tp* tag, the depth limit and the 16-byte comparator on the stack), `ret 18h`.
// Instantiation: std::sort<CThing**, CThingCompare_InDirectionOfAndNearestToHeuristicBitch> of
//   CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList (0x00979260 -> sort 0x00979870 (landed) -> here);
//   called by that sort (0x009798BA) and recursively by itself (0x00979818). The catalog "std_sort_QuickSort" is
//   descriptive.
// Callees: __median(a, b, c, comp) @ 0x00978920 (out of line in this TU, returns a reference), __unguarded_partition
//   @ 0x00978A80 (landed), __partial_sort(first, middle, last, _Tp*, comp) @ 0x00979650 (landed; STLport's partial_sort
//   inlined around it), itself.
// Shape: STLport 4.x `__introsort_loop` verbatim. The comparator (two C2DVectors with user copy constructors, so it is built dword by dword in the
//   argument area) is copied for each callee; the `sub esp,10h` both arms begin with is hoisted above the `depth_limit == 0` test; the partition's
//   comparator is built before the median's (right-to-left argument evaluation).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
