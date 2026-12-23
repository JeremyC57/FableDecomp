// CSymbolMap::FindSymbol(const CCharString& name, long& value) -- look the name up in the SLONGMap vector map (lower bound, then reject when the key sorts before the found entry); on a hit store the symbol's value and return true
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E5170, length 76 bytes. PDB: ?FindSymbol@CSymbolMap@@QBE_NABVCCharString@@AAJ@Z.
// Label correction: the catalog's "SymbolMap_Lookup" is CSymbolMap::FindSymbol(name, value&) (`ret 8`, bool in al).
// Callees: CVectorMap<CCharString,CSymbolInfo,CCompareString>::LowerBound @ 0x009E6910 (landed), CCharString::operator<
//   @ 0x009E6530 (`key < entry.first`).
// Model: the landed sibling GetSymbolSLONG (0x009E5120, landed as "CSymbolMap::Lookup"): PDB CSymbolMap {_padding_ +0,
//   SLONGMap +4}, CSymbolInfo {GroupName, EntryName, Val}, the retail 12-byte vector under the vector map.
// Shape: the inline map Find reads end() once after LowerBound and keeps it as the default result; the caller re-reads
//   end() from the member (`cmp esi,[ebx+8]`); the hit block stores `pair.second.Val` (+0xC) through the reference and
//   returns `mov al,1` on the fall-through, the miss returns the separate `xor al,al` tail.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005ac10e/respell/009e5170 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
