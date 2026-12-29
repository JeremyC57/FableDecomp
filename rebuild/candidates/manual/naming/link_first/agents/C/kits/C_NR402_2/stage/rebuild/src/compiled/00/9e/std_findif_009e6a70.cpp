// std::__find_if(pair<CCharString, CSymbolMap::CSymbolInfo>* first, pair<...>* last, CPred_HasGroupName pred, const random_access_iterator_tag&) -- STLport four-way unrolled find_if over the symbol map's entries: the first entry whose CSymbolInfo::GroupName equals the predicate's group name (CCharString equality: same data block, or same length and Compare == 0), else last
// Leaf: ??$__find_if@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@VCPred_HasGroupName@@@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PAU10@0VCPred_HasGroupName@@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E6A70, 432 bytes, /Gr `__fastcall` (first in ecx, last in edx), `ret 8`: the
//   4-byte predicate (one CCharString) by value, destroyed by the callee on the way out, plus the empty tag reference.
// Identity: the element is the 16-byte pair<CCharString, CSymbolMap::CSymbolInfo> of CSymbolMap's
//   CVectorMap<CCharString, CSymbolInfo, CCompareString<CSymbolInfo> > (the neighbouring 0x009E6410..0x009E7C70 rows), and the
//   compared field at +4 is CSymbolInfo::GroupName (PDB layout: GroupName +0, EntryName +4, Val +8). Callers: the
//   find_if wrapper 0x009E6F30 (copies the predicate with CCharString's copy ctor 0x0099EC30) and 0x009E73AC. The catalog
//   label "ParticleMorphs_FindEntryByKey" is wrong (no CParticleMorphs::CEntry here); the predicate is CPred_HasGroupName
//   (Ego_r.pdb, named by remove_if 0x009E7380).
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x009E7380, whose file uses this function, so its object holds it; it has no code of its own.
// Callees: CBasicString<char>::Compare 0x00411570 (`__fastcall`, the inlined CCharString equality),
//   CCharString::~CCharString 0x0099EAE0 (the by-value predicate).
// Shape: STLport 4.6 `__find_if` verbatim (trip count loop, then the 3/2/1 switch). The predicate's data block stays in
//   esi across every Compare call: Compare's body (0x00411570, FABLE_RETAIL_CBASICSTRING_COMPARE_BODY) is visible in that
//   file, so VC7.1 knows the call writes no memory.
#include "../src/compiled/00/9e/std_removeifpairCCharStringCSymbolInfoCPredHasGroupN_009e7380.cpp"
