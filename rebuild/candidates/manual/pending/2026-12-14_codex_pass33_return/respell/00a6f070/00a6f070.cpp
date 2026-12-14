// Leaf: ??$__unguarded_linear_insert@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@U12@V?$CCompareString@VC3DDummyObject@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DDummyObject@@@0@U10@V?$CCompareString@VC3DDummyObject@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DDummyObject.h"

typedef std::pair<CCharString, C3DDummyObject> Entry;
typedef CCompareString<C3DDummyObject> Compare;
template void FABLE_FASTCALL std::__unguarded_linear_insert<Entry*,Entry,Compare>(Entry*,Entry,Compare);
