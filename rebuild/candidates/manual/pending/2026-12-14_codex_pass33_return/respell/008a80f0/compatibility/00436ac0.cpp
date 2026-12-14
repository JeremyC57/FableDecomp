// Leaf: ?_M_insert_overflow@?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@IAEXPAPAVCThing@@ABQAV3@ABU__true_type@2@I_N@Z
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"

class CThing;
template void std::vector<CThing*>::_M_insert_overflow(CThing**, CThing* const&, const std::__true_type&, unsigned int, bool);
