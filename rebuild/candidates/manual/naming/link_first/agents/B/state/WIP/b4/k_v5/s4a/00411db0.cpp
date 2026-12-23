// Leaf: ?_M_fill_insert@?$vector@VCActionInputControl@@V?$allocator@VCActionInputControl@@@std@@@std@@QAEXPAVCActionInputControl@@IABV3@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"
template void std::vector<CActionInputControl, std::allocator<CActionInputControl> >::_M_fill_insert(CActionInputControl *, unsigned int, CActionInputControl const &);
