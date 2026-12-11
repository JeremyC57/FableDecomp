// Leaf: ?_M_clear@?$vector@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@IAEXXZ
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CThingCreatureBase;
namespace std {
template void vector<const CThingCreatureBase*>::_M_clear();
}
