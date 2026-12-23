// Leaf: ?_M_insert_overflow@?$vector@VCInputEventPackage@@V?$allocator@VCInputEventPackage@@@std@@@std@@IAEXPAVCInputEventPackage@@ABV3@ABU__false_type@2@I_N@Z
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CInputEventPackage.h"
#include "stlport/fable_containers.h"
template void std::vector<CInputEventPackage >::_M_insert_overflow(CInputEventPackage*, const CInputEventPackage&, const std::__false_type&, unsigned int, bool);
