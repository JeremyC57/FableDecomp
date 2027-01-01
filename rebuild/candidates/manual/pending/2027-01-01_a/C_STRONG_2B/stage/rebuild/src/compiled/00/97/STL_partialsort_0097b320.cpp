// std::__partial_sort(CThing** first, CThing** middle, CThing** last, CThing** valueType, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- partial sort of the take-cover candidate sort: heapify [first, middle), push every better element of [middle, last) through the heap, then sort the heap
// Leaf: ??$__partial_sort@PAPAVCThing@@PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x0c8de317@@@std@@YIXPAPAVCThing@@000VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x0c8de317@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097B320, 194 bytes (+ int3 padding to 208), __fastcall (/Gr algorithm TU: first
//   in ecx, middle in edx, last, the value-type tag and the comparator on the stack), `ret 18h`.
// Instantiation: the take-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureTakeCover::ProcessCoverThingList (0x0097AAE0 -> sort 0x0097B660); the second copy of the
//   0x00978xxx AdvanceInCover family (same bytes, own anonymous namespace ?A0xeaff0e08, own COMDATs).
// Callees: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() @ 0x0097ABF0, __make_heap @ 0x0097B0E0,
//   __adjust_heap @ 0x0097AF70, sort_heap @ 0x0097B2C0.
// Shape: STLport `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first)) __pop_heap(first, middle, i, T(*i), comp,
//   (int*)0); sort_heap(first, middle, comp);` with make_heap the inline front end of __make_heap.
// Label: catalog "std_sort_HeapSortFinalize_HeuristicBitch_Variant" -> the STLport 4.x std::__partial_sort
//   instantiation for CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware
//   names in Ego_r.pdb are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x0097AAE0 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureTakeCover_ProcessCoverThingList_0097aae0.cpp"
