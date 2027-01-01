// std::__final_insertion_sort(CThing** first, CThing** last, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- final pass of the advance-in-cover candidate sort: a guarded insertion sort of the first 16 elements, then the unguarded one for the rest
// Leaf: ??$__final_insertion_sort@PAPAVCThing@@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xe40e6d10@@@std@@YIXPAPAVCThing@@0VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xe40e6d10@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009792F0, 118 bytes (+ int3 padding to 128), __fastcall (/Gr algorithm TU: first
//   in ecx, last in edx, the comparator on the stack), `ret 10h`.
// Instantiation: the advance-in-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList (0x00979260 -> sort 0x00979870); the Ego_r.pdb
//   symbols carry the anonymous namespace ?A0xffab493a of CAIStateGroup_CreatureAdvanceInCover.cpp.
// Callees: __insertion_sort @ 0x00978DA0, __unguarded_insertion_sort_aux @ 0x00978B00.
// Shape: STLport `__final_insertion_sort` (threshold 16); `__unguarded_insertion_sort` is the inline front end passing the value-type tag `(CThing**)0`.
// Label: catalog "make_heap<CThing**,CThingCompare_BestForTargeting2>" -> the STLport 4.x
//   std::__final_insertion_sort instantiation for CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail
//   links STLport; the Dinkumware names in Ego_r.pdb are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
