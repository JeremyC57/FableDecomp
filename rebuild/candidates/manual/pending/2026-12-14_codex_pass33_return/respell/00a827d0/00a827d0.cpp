// Leaf: ??$__destroy_aux@PAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@YIXPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@0@0ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
namespace std {
template void FABLE_FASTCALL __destroy_aux(list<C2DLineF>*, list<C2DLineF>*, const __false_type&);
}
