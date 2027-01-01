// std::__partial_sort(CThing** first, CThing** middle, CThing** last, CThing** valueType, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- partial sort of the advance-in-cover candidate sort: heapify [first, middle), push every better element of [middle, last) through the heap, then sort the heap
// Leaf: ??$__partial_sort@PAPAVCThing@@PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x69a281a9@@@std@@YIXPAPAVCThing@@000VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x69a281a9@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00979650, 194 bytes, __fastcall (/Gr algorithm TU: first in ecx, middle in edx,
//   last, the value-type tag and the comparator on the stack), `ret 18h`.
// Instantiation: the advance-in-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList (0x00979260 -> sort 0x00979870); the Ego_r.pdb
//   symbols carry the anonymous namespace ?A0xffab493a of CAIStateGroup_CreatureAdvanceInCover.cpp.
// Callees: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() @ 0x00978790, __make_heap @ 0x00978D00,
//   __adjust_heap @ 0x00978B90, sort_heap @ 0x00979370.
// Shape: STLport `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first)) __pop_heap(first, middle, i, T(*i), comp,
//   (int*)0); sort_heap(first, middle, comp);` with make_heap the inline front end of __make_heap.
// Label: catalog "std_sort_HeapSortFinalize_HeuristicBitch" -> the STLport 4.x std::__partial_sort instantiation for
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware names in Ego_r.pdb
//   are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
