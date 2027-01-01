// std::__linear_insert(CThing** first, CThing** last, CThing* val, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- insertion step of the take-cover candidate sort: an element that sorts before the first is moved to the front with one memmove, any other goes through the unguarded insert
// Leaf: ??$__linear_insert@PAPAVCThing@@PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xd9872555@@@std@@YIXPAPAVCThing@@0PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xd9872555@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097B030, 107 bytes, __fastcall (/Gr algorithm TU: first in ecx, last in edx,
//   val and the comparator on the stack), `ret 14h`.
// Instantiation: the take-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureTakeCover::ProcessCoverThingList (0x0097AAE0 -> sort 0x0097B660); the second copy of the
//   0x00978xxx AdvanceInCover family (same bytes, own anonymous namespace ?A0xeaff0e08, own COMDATs).
// Callees: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() @ 0x0097ABF0, memmove (import thunk) @
//   0x00BFEAE6, __unguarded_linear_insert @ 0x0097ADA0.
// Shape: STLport `if (comp(val, *first)) { copy_backward(first, last, last + 1); *first = val; } else __unguarded_linear_insert(last, val, comp);` --
//   copy_backward over CThing* is `__copy_trivial_backward` = one memmove behind a `> 0` test.
// Label: catalog "std_sort_InsertionPoint_HeuristicBitch_Variant" -> the STLport 4.x std::__linear_insert
//   instantiation for CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware
//   names in Ego_r.pdb are a different build).
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x0097AAE0 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureTakeCover_ProcessCoverThingList_0097aae0.cpp"
