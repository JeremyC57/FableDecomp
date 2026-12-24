// std::__unguarded_insertion_sort_aux(first, last, (T*)0, comp) over the CSymbolMap entries -- every element goes through __unguarded_linear_insert
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@U12@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@std@@YIXPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@00V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E6D10, 83 bytes, `ret 8`.
// Callees: __unguarded_linear_insert 0x009E66F0, CCharString(const CCharString&) 0x0099EC30.
// Element: std::pair<CCharString, CSymbolMap::CSymbolInfo>, 16 bytes (Ego_r.pdb CSymbolInfo: GroupName, EntryName, Val); comparator
//   CCompareString<CSymbolMap::CSymbolInfo>, empty, by value. The engine is built with STLport 4.6, the PDB builds with Dinkumware, so no PDB lists
//   this function; the name is the STLport one on the types above, as in the landed sibling 0x009E66F0. /Gr algorithm unit: __fastcall.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"

typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> Entry;
typedef CCompareString<CSymbolMap::CSymbolInfo> Compare;
template void __fastcall std::__unguarded_insertion_sort_aux<Entry*,Entry,Compare>(Entry*,Entry*,Entry*,Compare);
