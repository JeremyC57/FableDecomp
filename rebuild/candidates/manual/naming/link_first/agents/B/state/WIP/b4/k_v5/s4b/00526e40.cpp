// Leaf: ??$__uninitialized_fill_n@PAVCThingTypeInfo@@IV1@@std@@YIPAVCThingTypeInfo@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CThingTypeInfo.h"
template CThingTypeInfo * std::__uninitialized_fill_n<CThingTypeInfo *, unsigned int, CThingTypeInfo>(CThingTypeInfo *, unsigned int, CThingTypeInfo const &, std::__false_type const &);
