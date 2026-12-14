// Leaf: ??$fill@PAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V12@@std@@YIXPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@0@0ABV10@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
template void FABLE_FASTCALL std::fill(Lines*, Lines*, const Lines&);
