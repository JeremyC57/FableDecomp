// std::__unguarded_partition(CThing** first, CThing** last, CThing* pivot, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- quicksort partition step of the advance-in-cover candidate sort: walk both ends towards the pivot and swap each out-of-place pair, returning the cut
// Leaf: ??$__unguarded_partition@PAPAVCThing@@PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xf0109987@@@std@@YIPAPAVCThing@@PAPAV1@0PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xf0109987@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00978A80, 126 bytes (+ int3 padding to 128), __fastcall (/Gr algorithm TU: first
//   in ecx, last in edx, pivot and the comparator on the stack), `ret 14h`.
// Instantiation: the advance-in-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList (0x00979260 -> sort 0x00979870); the Ego_r.pdb
//   symbols carry the anonymous namespace ?A0xffab493a of CAIStateGroup_CreatureAdvanceInCover.cpp.
// Callees: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() @ 0x00978790.
// Shape: STLport 4.x `__unguarded_partition` with an inline `iter_swap`; the comparator is copied into the argument area for each call.
// Label: catalog "std_sort_Partition_HeuristicBitch" -> the STLport 4.x std::__unguarded_partition instantiation for
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware names in Ego_r.pdb
//   are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
