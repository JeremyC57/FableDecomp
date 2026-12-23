// Leaf: ?_M_insert_overflow@?$vector@VC4DVector@@V?$allocator@VC4DVector@@@std@@@std@@IAEXPAVC4DVector@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
#include "stlport/fable_containers.h"
#include "engine/C4DVector.h"
template void std::vector<C4DVector, std::allocator<C4DVector> >::_M_insert_overflow(C4DVector *, C4DVector const &, std::__false_type const &, unsigned int, bool);
