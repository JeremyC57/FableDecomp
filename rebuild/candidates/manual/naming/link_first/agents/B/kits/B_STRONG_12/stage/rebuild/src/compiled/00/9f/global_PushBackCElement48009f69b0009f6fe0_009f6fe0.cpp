// std::vector<CInputEventPackage >::push_back -- STLport 4.6: append x, growing through _M_insert_overflow when full
// Leaf: ?push_back@?$vector@VCInputEventPackage@@V?$allocator@VCInputEventPackage@@@std@@@std@@QAEXABVCInputEventPackage@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F6FE0, oracle length 59 bytes.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "engine/CInputEventPackage.h"
#include "stlport/fable_containers.h"
template void std::vector<CInputEventPackage >::push_back(const CInputEventPackage&);
