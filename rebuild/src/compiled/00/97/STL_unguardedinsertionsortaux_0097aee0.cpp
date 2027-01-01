// std::__unguarded_insertion_sort_aux(CThing** first, CThing** last, CThing** valueType, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- unguarded insertion sort of the tail of the take-cover candidate sort (every element is moved left until the comparator stops it; the sorted 16-element head is the sentinel)
// Leaf: ??$__unguarded_insertion_sort_aux@PAPAVCThing@@PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x369f7140@@@std@@YIXPAPAVCThing@@00VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x369f7140@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097AEE0, 130 bytes (+ int3 padding to 144), __fastcall (/Gr algorithm TU: first
//   in ecx, last in edx, the value-type tag and the comparator on the stack), `ret 14h`.
// Instantiation: the take-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureTakeCover::ProcessCoverThingList (0x0097AAE0 -> sort 0x0097B660); the second copy of the
//   0x00978xxx AdvanceInCover family (same bytes, own anonymous namespace ?A0xeaff0e08, own COMDATs).
// Callees: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() @ 0x0097ABF0.
// Shape: STLport `for (i = first; i != last; ++i) __unguarded_linear_insert(i, T(*i), comp)` with the insert inlined.
// Label: catalog "std_sort_InsertionSort_HeuristicBitch_Variant" -> the STLport 4.x
//   std::__unguarded_insertion_sort_aux instantiation for CThingCompare_InDirectionOfAndNearestToHeuristicBitch
//   (retail links STLport; the Dinkumware names in Ego_r.pdb are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x0097AAE0 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureTakeCover_ProcessCoverThingList_0097aae0.cpp"
