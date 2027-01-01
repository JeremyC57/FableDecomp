// std::__insertion_sort(CThing** first, CThing** last, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- guarded insertion sort of the advance-in-cover candidate sort (each element goes through __linear_insert)
// Leaf: ??$__insertion_sort@PAPAVCThing@@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xef3111b1@@@std@@YIXPAPAVCThing@@0VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xef3111b1@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00978DA0, 75 bytes, __fastcall (/Gr algorithm TU: first in ecx, last in edx, the
//   comparator on the stack), `ret 10h`.
// Instantiation: the advance-in-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList (0x00979260 -> sort 0x00979870); the Ego_r.pdb
//   symbols carry the anonymous namespace ?A0xffab493a of CAIStateGroup_CreatureAdvanceInCover.cpp.
// Callees: __linear_insert @ 0x00978C50.
// Shape: STLport `if (first == last) return; for (i = first + 1; i != last; ++i) __linear_insert(first, i, *i, comp);` with __linear_insert out of line.
// Label: catalog "std_for_each" -> the STLport 4.x std::__insertion_sort instantiation for
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware names in Ego_r.pdb
//   are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
