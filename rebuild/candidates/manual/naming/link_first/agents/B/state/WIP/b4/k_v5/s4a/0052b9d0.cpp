// Leaf: ?_M_fill_insert@?$vector@VCThingTypeInfo@@V?$allocator@VCThingTypeInfo@@@std@@@std@@QAEXPAVCThingTypeInfo@@IABV3@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CThingTypeInfo.h"
template void std::vector<CThingTypeInfo, std::allocator<CThingTypeInfo> >::_M_fill_insert(CThingTypeInfo *, unsigned int, CThingTypeInfo const &);
