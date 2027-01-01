// std::__adjust_heap(CThing** first, int holeIndex, int len, CThing* val, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- sift a hole down to a leaf, then push_heap the value back up
// Leaf: ??$__adjust_heap@PAPAVCThing@@HPAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xa51b9186@@@std@@YIXPAPAVCThing@@HHPAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xa51b9186@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097AF70, 142 bytes, __fastcall (/Gr algorithm TU: first in ecx, holeIndex in edx,
//   len, val and the 16-byte comparator on the stack), `ret 18h`.
// Instantiation: the take-cover candidate sort std::sort<CThing**, CThingCompare_InDirectionOfAndNearestToHeuristicBitch>
//   (CAIStateGroup_CreatureTakeCover::ProcessCoverThingList 0x0097AAE0 -> sort 0x0097B660 -> partial_sort/make_heap ->
//   this). Caller evidence: landed __make_heap 0x0097B0E0 and __sort_heap 0x0097B2C0 call 0x0097AF70.
// Callees: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() @ 0x0097ABF0, __push_heap @ 0x0097ADF0.
// Shape: STLport 4.6 `__adjust_heap` (_heap.c). The comparator is copied by value into __push_heap's argument area; retail loads its words two ahead of
//   the stores (`mov ecx,[c+0] ; mov edx,[c+4] ; sub esp,10h ; mov eax,esp ...`).
// Label: catalog "_Adjust_heap<...>" is the Dinkumware spelling; retail links STLport 4.6 (std::__adjust_heap).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x0097AAE0 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureTakeCover_ProcessCoverThingList_0097aae0.cpp"
