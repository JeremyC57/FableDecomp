// Leaf: ??$fill@PAVCDegradableInfo@@V1@@std@@YIXPAVCDegradableInfo@@0ABV1@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CDegradableInfo.h"
#include "stlport/fable_containers.h"

namespace std {
template void FABLE_FASTCALL fill(CDegradableInfo*,CDegradableInfo*,const CDegradableInfo&);
}