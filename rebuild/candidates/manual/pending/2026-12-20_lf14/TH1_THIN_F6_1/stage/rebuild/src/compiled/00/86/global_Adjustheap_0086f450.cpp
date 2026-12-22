// void std::__adjust_heap<std::pair<EExpressionType, CExpressionSet::CEntry> *, int, std::pair<EExpressionType, CExpressionSet::CEntry>, CKeyPairCompareLess<EExpressionType, CExpr... -- heap sift-down of the expression table by expression type, then _Push_heap @ 0x0086F100
//   Was the stand-in label: _global::_Adjust_heap(pair<EExpressionType,CExpressionSet::CEntry>*, long, long, pair<EExpressionType,CExpressionSet::CEntry>, CKeyPairCompareLess<EExpressionType,CExp...
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@HU12@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@HHU10@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086F450, 149 bytes.
// Callee: 0x0086F100 _Push_heap (same instantiation).  Link-time __fastcall: first in ecx, hole in
// edx, then bottom, the 12-byte pair by value and the 4-byte comparator; `ret 0x14`.
// Element (12 bytes): EExpressionType key +0, CExpressionSet::CEntry +4 (PDB, 8 bytes: Type +0,
// AnimIndex +4).  CKeyPairCompareLess compares the keys (signed dword `jge`).  Element assignment
// is a 3-dword block copy (trivial operator=); the by-value pair is built in the _Push_heap slot
// word by word through `mov eax,esp`, the shape of a user-provided copy constructor.
// TU: VC7.1 emits ??$__adjust_heap@PAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@HU12@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@std@@YIXPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@HHU10@V?$CKeyPairCompareLess@W4EExpressionType@@VCEntry@CExpressionSet@@@@@Z as a pick-any COMDAT in the landed row 0x0086F930 (std_makeheap_0086f930.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/86/std_makeheap_0086f930.cpp"
