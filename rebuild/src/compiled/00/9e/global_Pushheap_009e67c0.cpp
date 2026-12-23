// _global::_Push_heap(pair<CCharString,CSymbolMap::CSymbolInfo>*, long, long, pair<CCharString,CSymbolMap::CSymbolInfo>, CCompareString<CSymbolMap::CSymbolInfo>) -- heap sift-up of the symbol map's (name, symbol info) pairs
// Leaf: ??$__push_heap@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@HU12@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@std@@YIXPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@HHU10@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E67C0, 205 bytes, `ret 0x18`.
// Callees: 0x009E6530 CCharString::FastCompare, 0x0099EFB0 CCharString::operator= (x3 per move),
// 0x0099EAE0 ~CCharString (x3 at the end).  Link-time __fastcall (/Gr algorithm TU): first in ecx,
// hole in edx, then top, the 16-byte pair by value and the empty comparator (4 + 0x10 + 4 = 0x18).
// CSymbolMap::CSymbolInfo (PDB, 12 bytes): CCharString GroupName +0, CCharString EntryName +4, long
// Val +8; the implicit pair assignment is three CCharString calls and a dword.
// CCompareString<T>: `a.first.FastCompare(b.first)` (CCharString::FastCompare @ 0x009E6530, out of line).
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"
typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> TElem;
typedef CCompareString<CSymbolMap::CSymbolInfo> TLess;
template void __fastcall std::__push_heap(TElem*, int, int, TElem, TLess);
