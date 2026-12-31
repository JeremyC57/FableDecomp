// CVectorMap<CCharString, CSymbolMap::CSymbolInfo, CCompareString<CSymbolMap::CSymbolInfo> >::Add(const CCharString& key, const CSymbolInfo& value) -- append the (key, value) pair to the unsorted record vector and mark the map dirty (sorted again before the next lookup)
// Leaf: ?Add@?$CVectorMap@VCCharString@@VCSymbolInfo@CSymbolMap@@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@@QAEXABVCCharString@@ABVCSymbolInfo@CSymbolMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E7C00, length 104 bytes (padded to 112).
// Name: the map type of CSymbolMap::SLONGMap (Ego_r.pdb); its neighbours 0x009E7590 (insertion sort), 0x009E7E40 (introsort) and 0x009E7C70 (DeallocateUnusedMemory) are the same map's helpers.
// Callees: CCharString copy constructor 0x0099EC30 (x3), std::vector<std::pair<CCharString, CSymbolInfo> >::push_back 0x009E7AB0, ~CCharString 0x0099EAE0 (x3).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CVECTORMAP_ADD
#include "engine/CSymbolMap.h"
typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> CSymbolPair;
namespace std { template<> void vector<CSymbolPair>::push_back(const CSymbolPair&); }   // 0x009E7AB0, out of line
template void CVectorMap<CCharString, CSymbolMap::CSymbolInfo, CCompareString<CSymbolMap::CSymbolInfo> >::Add(const CCharString&, const CSymbolMap::CSymbolInfo&);
