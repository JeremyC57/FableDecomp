// std::__median(CThing* const& a, CThing* const& b, CThing* const& c, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- STLport median-of-three pivot choice of the advance-in-cover candidates
// Leaf: ??$__median@PAVCThing@@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xceb60299@@@std@@YIABQAVCThing@@ABQAV1@00VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xceb60299@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00978920, 132 bytes (+int3 pad to 144), `__fastcall` `ret 14h` (&a in ecx, &b in
//   edx; &c and the 16-byte comparator by value on the stack); returns the chosen reference in eax.
// Callee: (anonymous namespace)::CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator()(const CThing*, const CThing*) const 0x00978790 (AdvanceInCover's own copy).
// Identity (proven): _Tp = CThing*, _Compare = CThingCompare_InDirectionOfAndNearestToHeuristicBitch. Its only caller is the __introsort_loop 0x00979760 of std::sort 0x00979870 (landed), called by CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList 0x00979260; the comparator lives in that TU's anonymous namespace (Ego_r.pdb ?A0xffab493a, two TUs define the class) and its operator() is 0x00978790; `ret 14h` is &c plus the 16-byte comparator.
//   Family H005: 7 bodies that differ only in the `ret` immediate (the comparator's size) and, for a comparator returning
//   the nearer pointer, `test eax,eax` for `test al,al`; retail has no identical-code folding, so each address is exactly
//   one instantiation. The manifest label "std_sort_Median3_HeuristicBitch" is descriptive.
// Shape: STLport 4.6 _algo.c __median verbatim (nested if/else returning a, b or c); each compare pushes the two element
//   values and calls the comparator out of line on `lea ecx,[esp+..]`, its own argument slot.
// Option S thin row: the function is instantiated by ProcessCoverThingList, in the unit 0x00979260 included below; no code of its own.
#include "../src/compiled/00/97/CAIStateGroupCreatureAdvanceInCover_ProcessCoverThingList_00979260.cpp"
