// Leaf: ??$_M_allocate_and_copy@PAPBVCThingCreatureBase@@@?$vector@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@IAEPAPBVCThingCreatureBase@@IPAPBV2@0@Z
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CThingCreatureBase;
namespace std {
template const CThingCreatureBase** vector<const CThingCreatureBase*>::_M_allocate_and_copy(
    unsigned, const CThingCreatureBase**, const CThingCreatureBase**);
}
