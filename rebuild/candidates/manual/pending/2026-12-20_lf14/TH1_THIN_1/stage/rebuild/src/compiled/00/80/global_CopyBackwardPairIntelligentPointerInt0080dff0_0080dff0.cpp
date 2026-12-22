// _global::CopyBackward_PairIntelligentPointerInt_0080dff0(const SPairIntelligentPointerInt* first, const SPairIntelligentPointerInt* last, SPairIntelligentPointerInt* result, const random_access_iterator_tag&, int*) -- assign [first, last) backwards onto the range ending at result ((thing pointer, int) pairs), return the moved-back result
// Leaf: ??$__copy_backward@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@PAU12@H@std@@YIPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0080DFF0, length 79 bytes (`ret 0Ch`).
// Identity: catalog `_Move<std::pair<CIntelligentPointer<CThing const>,NStealth::CDangerStatus>*>` is propagated: that pair is
//   16 bytes and the body is a BACKWARD copy (both pointers start at their ends and step down 12 bytes). The 12-byte
//   {CIntelligentPointer, int} element matches the caller label `make_pair<CIntelligentPointer<CThing>,int>` 0x0080E200;
//   the other caller is the vector insert-range 0x0080EF50.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 / SetPItem 0x00A01B90.
// TU: VC7.1 emits ??$__copy_backward@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@PAU12@H@std@@YIPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z as a pick-any COMDAT in the landed row 0x0080EF50 (stdvector_insert_0080ef50.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/80/stdvector_insert_0080ef50.cpp"
