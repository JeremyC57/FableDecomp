// Leaf: ??$__unguarded_partition@PAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@U12@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@std@@YIPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@PAU10@0U10@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
#include "engine/CVectorMap.h"

typedef std::pair<unsigned __int64,std::list<C2DLineF> > LineEntry;
typedef CKeyPairCompareLess<unsigned __int64,std::list<C2DLineF> > LineLess;
namespace std {
template LineEntry* FABLE_FASTCALL __unguarded_partition(LineEntry*, LineEntry*, LineEntry, LineLess);
}
