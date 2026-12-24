// _global::_Push_heap(pair<CCharString,C3DDummyObject>*, long, long, pair<CCharString,C3DDummyObject>, CCompareString<C3DDummyObject>) -- heap sift-up of named dummy objects by name
// Leaf: ??$__push_heap@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@HU12@V?$CCompareString@VC3DDummyObject@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DDummyObject@@@0@HHU10@V?$CCompareString@VC3DDummyObject@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6F1D0, 147 bytes, `ret 0x40`.
// Called by the landed _Adjust_heap @ 0x00A6FB40 (same instantiation; its model is reused here).
// Callees: 0x009E6530 CCharString::FastCompare, 0x0099EFB0 CCharString::operator=, 0x0099EAE0 ~CCharString.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the 0x38-byte pair by
// value and the empty comparator (4 + 0x38 + 4 = 0x40); the by-value pair is destroyed at the end.
// Element: CCharString name +0, C3DDummyObject +4 (PDB, 52 bytes: CMatrix3x4 Transform +0, long
// BoneIndex +0x30) -- trivially copyable, so the implicit pair assignment is the CCharString call
// plus `rep movsd` x13.
// CCompareString<T>: `a.first.FastCompare(b.first)` (CCharString::FastCompare @ 0x009E6530, out of line).
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29                 // CCharString::FastCompare declared
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32              // CCompareString
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33                     // its pair overload, through CCharString::FastCompare 0x009E6530
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DDummyObject.h"
#include "engine/CSymbolMap.h"
typedef std::pair<CCharString, C3DDummyObject> Entry;
typedef CCompareString<C3DDummyObject> Compare;
template void __fastcall std::__push_heap(Entry*, int, int, Entry, Compare);
