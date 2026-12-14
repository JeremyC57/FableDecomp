// Leaf: ??$__uninitialized_fill_n@PAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@IU12@@std@@YIPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64, Lines> Entry;
template Entry* FABLE_FASTCALL std::__uninitialized_fill_n(Entry*, unsigned int, const Entry&, const std::__false_type&);
