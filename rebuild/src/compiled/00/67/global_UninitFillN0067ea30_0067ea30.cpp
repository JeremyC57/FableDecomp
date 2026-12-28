// Leaf: ??$uninitialized_fill_n@PAVCDegradableInfo@@IV1@@std@@YIPAVCDegradableInfo@@PAV1@IABV1@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CDegradableInfo.h"
#include "stlport/fable_containers.h"

namespace std {
template CDegradableInfo* FABLE_FASTCALL uninitialized_fill_n(CDegradableInfo*,unsigned,const CDegradableInfo&);
}