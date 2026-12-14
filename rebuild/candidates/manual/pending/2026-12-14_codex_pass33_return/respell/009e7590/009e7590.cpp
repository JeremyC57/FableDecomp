// Leaf: ??$__insertion_sort@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@std@@YIXPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@0V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"

typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> Entry;
typedef CCompareString<CSymbolMap::CSymbolInfo> Compare;
template void FABLE_FASTCALL std::__insertion_sort<Entry*,Compare>(Entry*,Entry*,Compare);
