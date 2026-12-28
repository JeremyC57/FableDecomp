// Leaf: ?_M_insert_overflow@?$vector@VCDegradableInfo@@V?$allocator@VCDegradableInfo@@@std@@@std@@IAEXPAVCDegradableInfo@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CDegradableInfo.h"
#include "stlport/fable_containers.h"

namespace std {
template void vector<CDegradableInfo>::_M_insert_overflow(CDegradableInfo*,const CDegradableInfo&,const __false_type&,unsigned,bool);
}