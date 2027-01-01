// std::__unguarded_partition(CThing** first, CThing** last, CThing* pivot, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- quicksort partition step of the take-cover candidate sort: walk both ends towards the pivot and swap each out-of-place pair, returning the cut
// Leaf: ??$__unguarded_partition@PAPAVCThing@@PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xf9531df4@@@std@@YIPAPAVCThing@@PAPAV1@0PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xf9531df4@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097AE60, 126 bytes (+ int3 padding to 128), __fastcall (/Gr algorithm TU: first
//   in ecx, last in edx, pivot and the comparator on the stack), `ret 14h`.
// Instantiation: the take-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureTakeCover::ProcessCoverThingList (0x0097AAE0 -> sort 0x0097B660); the second copy of the
//   0x00978xxx AdvanceInCover family (same bytes, own anonymous namespace ?A0xeaff0e08, own COMDATs).
// Callees: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() @ 0x0097ABF0.
// Shape: STLport 4.x `__unguarded_partition` with an inline `iter_swap`; the comparator is copied into the argument area for each call.
// Label: catalog "std_sort_Partition_HeuristicBitch_Variant" -> the STLport 4.x std::__unguarded_partition
//   instantiation for CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware
//   names in Ego_r.pdb are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x0097AAE0 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureTakeCover_ProcessCoverThingList_0097aae0.cpp"
