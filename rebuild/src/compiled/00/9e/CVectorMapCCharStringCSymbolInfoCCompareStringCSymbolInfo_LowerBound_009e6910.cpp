// CVectorMap<CCharString,CSymbolInfo,CCompareString<CSymbolInfo> >::LowerBound(const CCharString& key) -- binary search of the sorted 16-byte entries for the first entry whose key does not sort before the key
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E6910, 77 bytes, `__fastcall`, `ret 4`, the entry pointer (STLport iterator) in eax.
// Instance: CSymbolMap's SLONGMap, CVectorMap<CCharString, CSymbolMap::CSymbolInfo, CCompareString<CSymbolInfo> > (the landed callers CSymbolMap::Lookup 0x009E5120 / FindSymbol 0x009E51C0 name this LowerBound). The manifest's value types are propagated across byte-identical bodies (the
//   entry stride here is 16 bytes), so the payload after the CCharString key is modelled opaque (12 bytes).
// Callees: CCharString::operator<(const CCharString&) const @ 0x009E6530 (the CCompareString "less", called on the
//   middle entry's key with the caller's key reference re-pushed every iteration).
// Body: Dinkumware-style lower bound -- count = (last - first) / sizeof(entry); halve, compare the middle entry,
//   step past it (`count -= half + 1`, emitted `or -1 ; sub ; add`) or keep the lower half.
// Order: the count is computed before `first` is copied from First (the other order loads First straight into ebp
//   and drops retail's `mov ebp,esi`).
// Layout: STLport vector {first, last, end_of_storage}; entry pair<CCharString, value>, key at +0 (one data pointer).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005ac10e/respell/009e6910 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?LowerBound@?$CVectorMap@VCCharString@@VCSymbolInfo@CSymbolMap@@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@@QBEPBU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@ABVCCharString@@@Z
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
typedef CVectorMap<CCharString,CSymbolMap::CSymbolInfo,CCompareString<CSymbolMap::CSymbolInfo> > SymbolIndex;
template SymbolIndex::const_iterator SymbolIndex::LowerBound(const CCharString&) const;
