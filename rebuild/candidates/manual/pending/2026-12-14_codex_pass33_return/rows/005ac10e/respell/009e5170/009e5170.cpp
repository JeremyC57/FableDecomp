// Flags: /O2 /Oy /W3
// Leaf: ?FindSymbol@CSymbolMap@@QBE_NABVCCharString@@AAJ@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_SYMBOL_MAP_CONST_COMPARE_PASS33
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_COUNT_FIRST
#include "fable_string.h"
#include "engine/CSymbolMap.h"
bool CSymbolMap::FindSymbol(const CCharString& name, long& value) const
{
    CVectorMap<CCharString, CSymbolInfo, CCompareString<CSymbolInfo> >::const_iterator it = SLONGMap.Find(name);
    if (it != SLONGMap.end()) {
        value = it->second.Val;
        return true;
    }
    return false;
}
