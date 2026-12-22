// std::pair<CCharString, CSymbolMap::CSymbolInfo> * std::__uninitialized_copy<std::pair<CCharString, CSymbolMap::CSymbolInfo> const *, std::pair<CCharString, CSymbolMap::CSymbolIn... -- placement copy-construct [first, last) of (name, symbol info) pairs, return the advanced result
//   Was the stand-in label: _global::UninitCopy_PairCharStringSymbolInfo_009e6270(const SPairCharStringSymbolInfo* first, const SPairCharStringSymbolInfo* last, SPairCharStringSymbolInfo* result,...
// Leaf: ??$__uninitialized_copy@PBU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E6270, length 102 bytes (`ret 8`).
// Identity: catalog `_Move<std::pair<CCharString,CSymbolMap::CSymbolInfo>*>` has the right element (16 bytes; the TU holds the
//   landed CVectorMap<CCharString,CSymbolInfo>::LowerBound 0x009E6910) but the wrong algorithm: this is the null-tested
//   placement copy `__uninitialized_copy`. Callers: fill_n 0x009E62E0, reserve 0x009E72C0, insert-range 0x009E73F0, push_back
//   0x009E77E0.
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30 (three per element).
// Other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling; link-fix only): 0x009E73F0 keeps `??$__uninitialized_copy@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@...`.
//   The tracker keeps this row open until those callers are respelt to this name.
// TU: VC7.1 emits ??$__uninitialized_copy@PBU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PBU10@0PAU10@ABU__false_type@0@@Z as a pick-any COMDAT in the landed row 0x009E72C0 (STLvectorpairCCharStringCSymbolInfo_reserve_009e72c0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/9e/STLvectorpairCCharStringCSymbolInfo_reserve_009e72c0.cpp"
