// Leaf: ?_M_fill_insert@?$vector@VCDegradableInfo@@V?$allocator@VCDegradableInfo@@@std@@@std@@QAEXPAVCDegradableInfo@@IABV3@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CDegradableInfo.h"
#include "stlport/fable_containers.h"
template void std::vector<CDegradableInfo>::_M_fill_insert(CDegradableInfo*, unsigned int, const CDegradableInfo&);
