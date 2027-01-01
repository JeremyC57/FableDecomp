// std::__make_heap(CThing** first, CThing** last, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp, CThing** valueType, int* distanceType) -- heapify step of the advance-in-cover candidate sort: sift each parent down from (len-2)/2 to 0
// Leaf: ??$__make_heap@PAPAVCThing@@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x30c2494f@@PAV1@H@std@@YIXPAPAVCThing@@0VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x30c2494f@@0PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00978D00, 91 bytes, __fastcall (/Gr algorithm TU: first in ecx, last in edx, the
//   comparator and the two type tags on the stack), `ret 18h`.
// Instantiation: the advance-in-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList (0x00979260 -> sort 0x00979870); the Ego_r.pdb
//   symbols carry the anonymous namespace ?A0xffab493a of CAIStateGroup_CreatureAdvanceInCover.cpp.
// Callees: __adjust_heap @ 0x00978B90.
// Shape: STLport `__make_heap` loop (`if (parent == 0) return; parent--;`).
// Label: catalog "std_make_heap_helper_HeuristicBitch" -> the STLport 4.x std::__make_heap instantiation for
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware names in Ego_r.pdb
//   are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
