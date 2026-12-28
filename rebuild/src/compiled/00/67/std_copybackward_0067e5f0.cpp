// Leaf: ??$__copy_backward@PAVCDegradableInfo@@PAV1@H@std@@YIPAVCDegradableInfo@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CDegradableInfo.h"
#include "stlport/fable_containers.h"

namespace std {
template CDegradableInfo* FABLE_FASTCALL __copy_backward(CDegradableInfo*,CDegradableInfo*,CDegradableInfo*,const random_access_iterator_tag&,int*);
}