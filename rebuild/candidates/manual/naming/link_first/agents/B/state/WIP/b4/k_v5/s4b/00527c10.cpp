// Leaf: ??$fill@PAVCThingTypeInfo@@V1@@std@@YIXPAVCThingTypeInfo@@0ABV1@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CThingTypeInfo.h"
template void std::fill<CThingTypeInfo *, CThingTypeInfo>(CThingTypeInfo *, CThingTypeInfo *, CThingTypeInfo const &);
