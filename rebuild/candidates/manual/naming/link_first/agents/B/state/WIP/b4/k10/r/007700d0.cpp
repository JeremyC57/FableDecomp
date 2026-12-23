// Leaf: ?_M_insert_overflow@?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@IAEXPAU?$pair@VC3DVector@@V1@@2@ABU32@ABU__false_type@2@I_N@Z
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<C3DVector, C3DVector> >::_M_insert_overflow(std::pair<C3DVector, C3DVector>*, const std::pair<C3DVector, C3DVector>&, const std::__false_type&, unsigned int, bool);
