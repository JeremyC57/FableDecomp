// std::sort(first, last, comp) over the CSymbolMap entries -- the introsort loop to depth 2*lg(n), then the final insertion sort (inline, threshold 16)
// Leaf: ??$sort@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@std@@YIXPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@0V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E7E40, 115 bytes.
// Callees: __introsort_loop 0x009E7D30, __insertion_sort 0x009E7590, __unguarded_insertion_sort_aux 0x009E6D10.
// Element: std::pair<CCharString, CSymbolMap::CSymbolInfo>, 16 bytes (Ego_r.pdb CSymbolInfo: GroupName, EntryName, Val); comparator
//   CCompareString<CSymbolMap::CSymbolInfo>, empty, by value. The engine is built with STLport 4.6, the PDB builds with Dinkumware, so no PDB lists
//   this function; the name is the STLport one on the types above, as in the landed sibling 0x009E66F0. /Gr algorithm unit: __fastcall.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"

typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> Entry;
typedef CCompareString<CSymbolMap::CSymbolInfo> Compare;
template void __fastcall std::sort<Entry*,Compare>(Entry*,Entry*,Compare);
