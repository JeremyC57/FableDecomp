// std::__uninitialized_copy<std::pair<CCharString, CSymbolMap::CSymbolInfo>*, std::pair<CCharString, CSymbolMap::CSymbolInfo>*> (STLport _uninitialized.h): placement
// copy-construct [first, last) of 16-byte (name, symbol info) pairs, return the end of the copy.
// Leaf: ??$__uninitialized_copy@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E6270, length 102 bytes (`ret 8`).
// Callers: vector<pair<CCharString, CSymbolInfo> >: _M_fill_insert's fill_n 0x009E62E0, reserve 0x009E72C0, _M_range_insert 0x009E73F0, _M_insert_overflow 0x009E77E0.
//   All of them name it with plain pair pointers (reserve through _M_allocate_and_copy<pair*>).
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30, for the key and the two names of CSymbolInfo.
// TU: VC7.1 emits the function as a pick-any COMDAT of the landed row 0x009E72C0, which is included with no code of its own (one retail compiland).
#include "../src/compiled/00/9e/STLvectorpairCCharStringCSymbolInfo_reserve_009e72c0.cpp"
