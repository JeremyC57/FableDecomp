// std::sort(CThing** first, CThing** last, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- entry of the take-cover candidate sort: introsort to depth 2*lg(n), then the final insertion sort
// Leaf: ??$sort@PAPAVCThing@@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xacdd8a63@@@std@@YIXPAPAVCThing@@0VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xacdd8a63@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097B660, 125 bytes, __fastcall (/Gr algorithm TU: first in ecx, last in edx,
//   the comparator on the stack), `ret 10h`.
// Instantiation: the take-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureTakeCover::ProcessCoverThingList (0x0097AAE0 -> sort 0x0097B660); the second copy of the
//   0x00978xxx AdvanceInCover family (same bytes, own anonymous namespace ?A0xeaff0e08, own COMDATs).
// Callees: __introsort_loop @ 0x0097B4E0, __final_insertion_sort @ 0x0097B240.
// Shape: STLport `if (first != last) { __introsort_loop(first, last, (T*)0, __lg(last - first) * 2, comp); __final_insertion_sort(first, last, comp);
//   }`; `__lg` is the shift-count loop.
// Label: catalog "std_sort_Introsort_HeuristicBitch_Variant" -> the STLport 4.x std::sort instantiation for
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware names in Ego_r.pdb
//   are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x0097AAE0 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureTakeCover_ProcessCoverThingList_0097aae0.cpp"
