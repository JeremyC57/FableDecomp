// Leaf: ??$__copy_backward@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@PAU12@H@std@@YIPAU?$pair@VCCharString@@VC3DDummyObject@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DDummyObject.h"

typedef std::pair<CCharString, C3DDummyObject> Entry;
typedef CCompareString<C3DDummyObject> Compare;
template Entry* FABLE_FASTCALL std::__copy_backward<Entry*,Entry*,int>(Entry*,Entry*,Entry*,const std::random_access_iterator_tag&,int*);
