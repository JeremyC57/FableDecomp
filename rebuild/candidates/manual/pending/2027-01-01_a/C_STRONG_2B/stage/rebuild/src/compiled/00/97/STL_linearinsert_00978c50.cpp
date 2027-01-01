// std::__linear_insert(CThing** first, CThing** last, CThing* val, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- insertion step of the advance-in-cover candidate sort: an element that sorts before the first is moved to the front with one memmove, any other goes through the unguarded insert
// Leaf: ??$__linear_insert@PAPAVCThing@@PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x7655ebb4@@@std@@YIXPAPAVCThing@@0PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x7655ebb4@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00978C50, 107 bytes, __fastcall (/Gr algorithm TU: first in ecx, last in edx,
//   val and the comparator on the stack), `ret 14h`.
// Instantiation: the advance-in-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList (0x00979260 -> sort 0x00979870); the Ego_r.pdb
//   symbols carry the anonymous namespace ?A0xffab493a of CAIStateGroup_CreatureAdvanceInCover.cpp.
// Callees: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() @ 0x00978790, memmove (import thunk) @
//   0x00BFEAE6, __unguarded_linear_insert @ 0x009789B0.
// Shape: STLport `if (comp(val, *first)) { copy_backward(first, last, last + 1); *first = val; } else __unguarded_linear_insert(last, val, comp);` --
//   copy_backward over CThing* is `__copy_trivial_backward` = one memmove behind a `> 0` test.
// Label: catalog "std_sort_InsertionPoint_HeuristicBitch" -> the STLport 4.x std::__linear_insert instantiation for
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware names in Ego_r.pdb
//   are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
