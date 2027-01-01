// std::__push_heap(CThing** first, int holeIndex, int topIndex, CThing* val, (anonymous namespace)::CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- STLport heap sift-up: while the hole is below the top and comp(parent, val) holds, move the parent down; then store val in the hole
// Leaf: ??$__push_heap@PAPAVCThing@@HPAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x8c8caba7@@@std@@YIXPAPAVCThing@@HHPAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x8c8caba7@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00978A00, 97 bytes, /Gr __fastcall (first ecx, holeIndex edx; topIndex, val and the
//   comparator on the stack), `ret 18h`.
// Identity (proven): only caller std::__adjust_heap 0x00978B90 of the advance-in-cover sort std::sort<CThing**, CThingCompare_InDirectionOfAndNearestToHeuristicBitch> (landed siblings 0x00978A80 __unguarded_partition / 0x00978C50 __linear_insert / 0x00978D00 __make_heap); comparator 0x00978790, the 16-byte anonymous-namespace functor of CAIStateGroup_CreatureAdvanceInCover.cpp (Ego_r.pdb) -> `ret 18h`.
// Shape (family K019, representative 0x00748880): STLport 4.6 _heap.c `parent = (hole - 1) / 2; while (hole > top &&
//   comp(*(first + parent), val)) { *(first + hole) = *(first + parent); hole = parent; parent = (hole - 1) / 2; }
//   *(first + hole) = val;` (SGI `hole > top`, signed divides by 2 through cdq/sub/sar).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
