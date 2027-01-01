// std::__adjust_heap(CThing** first, int holeIndex, int len, CThing* val, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- sift a hole down to a leaf, then push_heap the value back up
// Leaf: ??$__adjust_heap@PAPAVCThing@@HPAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x61bb7add@@@std@@YIXPAPAVCThing@@HHPAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x61bb7add@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00978B90, 142 bytes, __fastcall (first in ecx, holeIndex in edx,
//   len, val and the 16-byte comparator on the stack), `ret 18h`.
// PDB: Ego_r 0x0099FF00 and FableWin 0x02C176F0 both spell the Dinkumware
//   ??$_Adjust_heap@PAPAVCThing@@HPAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xffab493a@@@std@@YIX...
//   The bytes are the STLport 4.6 __adjust_heap body, same as the landed twin 0x0097AF70.
// Callees: comparator operator() 0x00978790, __push_heap 0x00978A00.
// Shape: STLport 4.6 `__adjust_heap` (_heap.c). The comparator is copied by value into __push_heap's argument area; retail loads its words two ahead of
//   the stores (`mov ecx,[c+0] ; mov edx,[c+4] ; sub esp,10h ; mov eax,esp ...`).
// Label: catalog "_Adjust_heap<...>" is the Dinkumware spelling; retail links STLport 4.6 (std::__adjust_heap).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
