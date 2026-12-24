// std::__linear_insert(first, last, value, comp) over the CSymbolMap entries -- put a by-value entry into the sorted prefix [first, last)
// Leaf: ??$__linear_insert@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@U12@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@std@@YIXPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@0U10@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E6FA0, 185 bytes.
// Callees: CCharString::FastCompare 0x009E6530, __copy_backward 0x009E6410, CCharString::operator= 0x0099EFB0, CCharString(const CCharString&)
//   0x0099EC30, __unguarded_linear_insert 0x009E66F0, ~CCharString 0x0099EAE0.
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
#include "fable_string.h"
#include "engine/CSymbolMap.h"

typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> Entry;
typedef CCompareString<CSymbolMap::CSymbolInfo> Compare;
template void FABLE_FASTCALL std::__linear_insert<Entry*,Entry,Compare>(Entry*,Entry*,Entry,Compare);
