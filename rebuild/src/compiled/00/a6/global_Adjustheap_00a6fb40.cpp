// _global::_Adjust_heap(pair<CCharString,C3DDummyObject>*, long, long, pair<CCharString,C3DDummyObject>, CCompareString<C3DDummyObject>) -- heap sift-down of named dummy objects by name, then _Push_heap @ 0x00A6F1D0
// Leaf: ??$__adjust_heap@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@HU12@V?$CCompareString@VC3DDummyObject@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DDummyObject@@@0@HHU10@V?$CCompareString@VC3DDummyObject@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6FB40, 224 bytes.
// Callees: 0x009E6530 CCharString::FastCompare (out of line), 0x0099EFB0 CCharString::operator=,
// 0x0099EC30 CCharString copy ctor, 0x0099EAE0 ~CCharString, 0x00A6F1D0 _Push_heap (same
// instantiation).  Link-time __fastcall: first in ecx, hole in edx, then bottom, the 0x38-byte pair
// by value and the 4-byte comparator; `ret 0x40`.
// Element (0x38 bytes): CCharString name +0, C3DDummyObject +4 (PDB, 52 bytes: CMatrix3x4 Transform
// +0, long BoneIndex +0x30) -- trivially copyable, so the implicit pair copy/assignment is the
// CCharString call plus `rep movsd` of 13 dwords; edi is needed for the block move, so `first` is
// kept in the frame next to `top`.  The by-value pair is destroyed here at the end.
// Shape: VC7.1 <algorithm> `_Adjust_heap`; the bottom case reuses idx (`first[idx - 1]`).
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
template void __fastcall std::__adjust_heap(Entry*, int, int, Entry, Compare);
