// _global::_Push_heap(pair<float,CCharString>*, long, long, pair<float,CCharString>, CKeyPairCompareLess<float,CCharString>) -- heap sift-up of (score, name) pairs by score
// Leaf: ??$__push_heap@PAU?$pair@MVCCharString@@@std@@HU12@V?$CKeyPairCompareLess@MVCCharString@@@@@std@@YIXPAU?$pair@MVCCharString@@@0@HHU10@V?$CKeyPairCompareLess@MVCCharString@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CFE10, 119 bytes, `ret 0x10`.
// Called by the landed _Adjust_heap @ 0x004D0590 (same instantiation; its model is reused here).
// Callees: 0x0099EFB0 CCharString::operator=, 0x0099EAE0 ~CCharString.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the 8-byte pair by
// value and the empty comparator (4 + 8 + 4 = 0x10); the by-value pair is destroyed at the end.
// CKeyPairCompareLess<float,...>: `a.first < b.first` (`fld [parent] ; fcomp [value] ; test ah,5 ; jp`).
// The implicit pair assignment moves the float through eax inside the loop but through the FPU
// (`fld [esp+18h] ... fstp`) for the final drop from the value slot -- both are the same source.
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "engine/CScriptInfo.h"
#include "engine/CVectorMap.h"
typedef std::pair<float, CCharString> TEntry;
template void __fastcall std::__push_heap(TEntry*, int, int, TEntry, CKeyPairCompareLess<float, CCharString>);
