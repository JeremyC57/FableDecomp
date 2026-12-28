// Leaf: ?_M_fill_insert@?$vector@VCDegradableInfo@@V?$allocator@VCDegradableInfo@@@std@@@std@@IAEXPAVCDegradableInfo@@IABV3@@Z
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CDegradableInfo.h"
#include "stlport/fable_containers.h"
namespace std {
template void vector<CDegradableInfo>::_M_fill_insert(iterator, size_type, const value_type&);
}