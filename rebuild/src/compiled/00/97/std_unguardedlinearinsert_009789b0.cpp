// std::__unguarded_linear_insert(CThing** last, CThing* val, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- STLport insertion-sort step: shift the elements that sort after val up by one, then drop val into the hole
// Leaf: ??$__unguarded_linear_insert@PAPAVCThing@@PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x195ac042@@@std@@YIXPAPAVCThing@@PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x195ac042@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009789B0, 67 bytes, __fastcall (last ecx, val edx, the 16-byte comparator by value on the stack), `ret 16`.
// Identity (proven): reloc_bindings ??$__unguarded_linear_insert@PAPAVCThing@@PAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x..@@@std@@YI... (the CAIStateGroup_CreatureAdvanceInCover TU's anonymous-namespace comparator; the hash is TU-specific); caller the landed __linear_insert 0x00978C50.
// Callee: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() 0x00978790 (thiscall on the comparator's argument slot).
// Shape (family K128, representative 0x00514050): STLport 4.6 `__next = __last; --__next; while (__comp(__val, *__next)) {
//   *__last = *__next; __last = __next; --__next; } *__last = __val;` with the comparator out of line.
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
