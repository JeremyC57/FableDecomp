// std::vector::push_back(...) -- Append a record, growing storage if necessary.
// Leaf: ?push_back@?$vector@VCSymbolInfo@CSymbolMap@@V?$allocator@VCSymbolInfo@CSymbolMap@@@std@@@std@@QAEXABVCSymbolInfo@CSymbolMap@@@Z
// Identity: Own GetSymbolsFromGroupName009e5290 outputs CArray<CSymbolInfo>; original GroupName/EntryName/Val and class V. Helpers009e5fa0/009e5fe0/_M_clear009e7250.
// Layout: the element is CSymbolMap::CSymbolInfo of engine/CSymbolMap.h, 12 bytes; std::vector is the one of stlport/fable_containers.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSymbolMap.h"
namespace std { template<> void vector<CSymbolMap::CSymbolInfo>::_M_insert_overflow(CSymbolMap::CSymbolInfo*, const CSymbolMap::CSymbolInfo&, const __false_type&, unsigned int, bool); }   // 0x009E76F0 has its own row
template void std::vector<CSymbolMap::CSymbolInfo>::push_back(const CSymbolMap::CSymbolInfo&);
