// CVectorMap<CCharString, CSymbolMap::CSymbolInfo, CCompareString<CSymbolMap::CSymbolInfo> >::Update() -- if Dirty: std::sort over the elements, then clear Dirty
// Leaf: ?Update@?$CVectorMap@VCCharString@@VCSymbolInfo@CSymbolMap@@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E7EE0; unreferenced in retail (no call, no data).
// Identity: it calls the std::sort instance 0x009E7E40, which the landed 0x009E5C60 binds with this element.
// Twin: 0x009E7EC0 is the Sort of the same map.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#include "engine/CSymbolMap.h"
#include "engine/CVectorMap.h"
template void CVectorMap<CCharString, CSymbolMap::CSymbolInfo, CCompareString<CSymbolMap::CSymbolInfo> >::Update();
