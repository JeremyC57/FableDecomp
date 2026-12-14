// Leaf: ??$__uninitialized_fill_n@PAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@IV12@@std@@YIPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@0@PAV10@IABV10@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
template Lines* FABLE_FASTCALL std::__uninitialized_fill_n(Lines*, unsigned int, const Lines&, const std::__false_type&);
