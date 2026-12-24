// CVectorMap<CCharString, CSymbolMap::CSymbolInfo, CCompareString<CSymbolMap::CSymbolInfo> >::Insert(const CCharString& key, const CSymbolInfo& value) -- append the pair, mark the map dirty
// Leaf: ?Insert@?$CVectorMap@VCCharString@@VCSymbolInfo@CSymbolMap@@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@@QAEXABVCCharString@@ABVCSymbolInfo@CSymbolMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E7C00, 104 bytes, `ret 8`. FableWin.pdb has the name.
// Callees: CCharString copy constructor 0x0099EC30 (x3), vector<pair<CCharString, CSymbolInfo> >::push_back 0x009E7AB0, ~CCharString 0x0099EAE0 (x3).
// Model: the shared engine/CSymbolMap.h and engine/CVectorMap.h; `this` holds the record vector at +0x00 and Dirty at +0x0D.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "engine/CSymbolMap.h"
template void CVectorMap<CCharString, CSymbolMap::CSymbolInfo, CCompareString<CSymbolMap::CSymbolInfo> >::Insert(const CCharString&,
    const CSymbolMap::CSymbolInfo&);
