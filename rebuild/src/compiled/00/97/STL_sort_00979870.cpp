// std::sort(CThing** first, CThing** last, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- entry of the advance-in-cover candidate sort: introsort to depth 2*lg(n), then the final insertion sort
// Leaf: ??$sort@PAPAVCThing@@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xa4711577@@@std@@YIXPAPAVCThing@@0VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xa4711577@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00979870, 125 bytes, __fastcall (/Gr algorithm TU: first in ecx, last in edx,
//   the comparator on the stack), `ret 10h`.
// Instantiation: the advance-in-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList (0x00979260 -> sort 0x00979870); the Ego_r.pdb
//   symbols carry the anonymous namespace ?A0xffab493a of CAIStateGroup_CreatureAdvanceInCover.cpp.
// Callees: __introsort_loop @ 0x00979760, __final_insertion_sort @ 0x009792F0.
// Shape: STLport `if (first != last) { __introsort_loop(first, last, (T*)0, __lg(last - first) * 2, comp); __final_insertion_sort(first, last, comp);
//   }`; `__lg` is the shift-count loop.
// Label: catalog "std_sort_Introsort_HeuristicBitch" -> the STLport 4.x std::sort instantiation for
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware names in Ego_r.pdb
//   are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
