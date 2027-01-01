// std::__median(CThing* const& a, CThing* const& b, CThing* const& c, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- STLport median-of-three pivot choice of the take-cover candidates
// Leaf: ??$__median@PAVCThing@@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x03435ae2@@@std@@YIABQAVCThing@@ABQAV1@00VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x03435ae2@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0097AD10, 132 bytes (+int3 pad to 144), `__fastcall` `ret 14h` (&a in ecx, &b in
//   edx; &c and the 16-byte comparator by value on the stack); returns the chosen reference in eax.
// Callee: (anonymous namespace)::CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator()(const CThing*, const CThing*) const 0x0097ABF0 (TakeCover's own copy).
// Identity (proven): _Tp = CThing*, _Compare = CThingCompare_InDirectionOfAndNearestToHeuristicBitch. Its only caller is the __introsort_loop 0x0097B4E0 of std::sort 0x0097B660, called by CAIStateGroup_CreatureTakeCover::ProcessCoverThingList 0x0097AAE0; the second copy of the 0x00978xxx family (Ego_r.pdb ?A0xeaff0e08, its own COMDATs; landed sort_heap 0x0097B2C0 is the same instantiation); its operator() is 0x0097ABF0.
//   Family H005: 7 bodies that differ only in the `ret` immediate (the comparator's size) and, for a comparator returning
//   the nearer pointer, `test eax,eax` for `test al,al`; retail has no identical-code folding, so each address is exactly
//   one instantiation. The manifest label "std_sort_Median3_HeuristicBitch_Variant" is descriptive.
// Shape: STLport 4.6 _algo.c __median verbatim (nested if/else returning a, b or c); each compare pushes the two element
//   values and calls the comparator out of line on `lea ecx,[esp+..]`, its own argument slot.
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x0097AAE0 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureTakeCover_ProcessCoverThingList_0097aae0.cpp"
