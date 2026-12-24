// 00a71a40 SGI::SortHeap_string56_00a71a40
// Leaf: ??$sort_heap@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@V?$CCompareString@VC3DDummyObject@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DDummyObject@@@0@0V?$CCompareString@VC3DDummyObject@@@@@Z
// Flags: /O2 /Oy /Gr
// Layout: no engine CCharString header exists; retail holds one data pointer, ctor 0099ec30, assignment 0099efb0, dtor 0099eae0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29                 // CCharString::FastCompare declared
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32              // CCompareString
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33                     // its pair overload, through CCharString::FastCompare 0x009E6530
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DDummyObject.h"
#include "engine/CSymbolMap.h"
typedef std::pair<CCharString, C3DDummyObject> Entry;
typedef CCompareString<C3DDummyObject> Compare;
template void __fastcall std::sort_heap(Entry*, Entry*, Compare);
