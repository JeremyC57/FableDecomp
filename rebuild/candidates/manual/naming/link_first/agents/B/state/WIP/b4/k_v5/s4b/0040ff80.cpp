// Leaf: ??$__uninitialized_copy@PAVCActionInputControl@@PAV1@@std@@YIPAVCActionInputControl@@PAV1@00ABU__false_type@0@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"
template CActionInputControl * std::__uninitialized_copy<CActionInputControl *, CActionInputControl *>(CActionInputControl *, CActionInputControl *, CActionInputControl *, std::__false_type const &);
