// std::fill(pair<EBodyLocation,CWoundMorphs::CEntry>* first, pair<EBodyLocation,CWoundMorphs::CEntry>* last, const pair<EBodyLocation,CWoundMorphs::CEntry>& val) -- assign val to every 0x2C-byte wound-morph entry in [first, last)
// Leaf: ??$fill@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@@std@@YIXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@0@0ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00758220, 40 bytes, `ret 4` (link-time __fastcall: first in ecx, last in edx, the
//   value reference on the stack). No callees.
// Callers: 0x00759336 and 0x00759387, both inside vector<pair<EBodyLocation,CEntry>>::_M_fill_insert (0x00759290), which
//   copies its value into a frame temporary and fills the opened gap from it -- so the element is the CWoundMorphs map
//   entry (stride 0x2C, the 0x2E8BA2E9 divide by 44 in that caller).
// Label: the manifest's `_Fill<CHeroMarriageInfo*,CHeroMarriageInfo>` is a propagation over the byte-identical skeleton
//   (STLport spells the algorithm `fill`); the element type comes from the caller.
// TU: VC7.1 emits ??$fill@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@@std@@YIXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@0@0ABU10@@Z as a pick-any COMDAT in the landed row 0x00759290 (stdvector_Mfillinsert_00759290.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/75/stdvector_Mfillinsert_00759290.cpp"
