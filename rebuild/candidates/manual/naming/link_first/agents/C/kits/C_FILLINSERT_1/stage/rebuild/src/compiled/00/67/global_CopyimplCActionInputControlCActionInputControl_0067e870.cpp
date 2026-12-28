// Leaf: ??$__uninitialized_copy@PAVCDegradableInfo@@PAV1@@std@@YIPAVCDegradableInfo@@PAV1@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CDegradableInfo.h"
#include "stlport/fable_containers.h"

namespace std {
template CDegradableInfo* FABLE_FASTCALL __uninitialized_copy(CDegradableInfo*,CDegradableInfo*,CDegradableInfo*,const __false_type&);
}