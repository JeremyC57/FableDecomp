// Leaf: ?_M_insert_overflow@?$vector@VCActionInputControl@@V?$allocator@VCActionInputControl@@@std@@@std@@IAEXPAVCActionInputControl@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"
template void std::vector<CActionInputControl, std::allocator<CActionInputControl> >::_M_insert_overflow(CActionInputControl *, CActionInputControl const &, std::__false_type const &, unsigned int, bool);
