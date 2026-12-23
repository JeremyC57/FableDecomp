// Leaf: ??$__uninitialized_copy@PAVCThingTypeInfo@@PAV1@@std@@YIPAVCThingTypeInfo@@PAV1@00ABU__false_type@0@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CThingTypeInfo.h"
template CThingTypeInfo * std::__uninitialized_copy<CThingTypeInfo *, CThingTypeInfo *>(CThingTypeInfo *, CThingTypeInfo *, CThingTypeInfo *, std::__false_type const &);
