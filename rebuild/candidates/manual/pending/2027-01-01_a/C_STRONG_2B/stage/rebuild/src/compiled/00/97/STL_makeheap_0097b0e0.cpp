// std::__make_heap(CThing** first, CThing** last, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp, CThing** valueType, int* distanceType) -- heapify step of the take-cover candidate sort: sift each parent down from (len-2)/2 to 0
// Leaf: ??$__make_heap@PAPAVCThing@@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x3e2abb50@@PAV1@H@std@@YIXPAPAVCThing@@0VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x3e2abb50@@0PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097B0E0, 91 bytes, __fastcall (/Gr algorithm TU: first in ecx, last in edx, the
//   comparator and the two type tags on the stack), `ret 18h`.
// Instantiation: the take-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureTakeCover::ProcessCoverThingList (0x0097AAE0 -> sort 0x0097B660); the second copy of the
//   0x00978xxx AdvanceInCover family (same bytes, own anonymous namespace ?A0xeaff0e08, own COMDATs).
// Callees: __adjust_heap @ 0x0097AF70.
// Shape: STLport `__make_heap` loop (`if (parent == 0) return; parent--;`).
// Label: catalog "std_make_heap_helper_HeuristicBitch_Variant" -> the STLport 4.x std::__make_heap instantiation for
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware names in Ego_r.pdb
//   are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x0097AAE0 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureTakeCover_ProcessCoverThingList_0097aae0.cpp"
