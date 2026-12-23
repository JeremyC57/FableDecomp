// Leaf: ??$__copy_backward@PAVCThingTypeInfo@@PAV1@H@std@@YIPAVCThingTypeInfo@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CThingTypeInfo.h"
template CThingTypeInfo * std::__copy_backward<CThingTypeInfo *, CThingTypeInfo *, int>(CThingTypeInfo *, CThingTypeInfo *, CThingTypeInfo *, std::random_access_iterator_tag const &, int *);
