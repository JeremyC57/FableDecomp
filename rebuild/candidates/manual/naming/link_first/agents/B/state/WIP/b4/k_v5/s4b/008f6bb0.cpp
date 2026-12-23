// Leaf: ?_M_insert_overflow@?$vector@VCHeightMapCell@@V?$allocator@VCHeightMapCell@@@std@@@std@@IAEXPAVCHeightMapCell@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
#include "stlport/fable_containers.h"
#include "engine/CHeightMapCell.h"
template void std::vector<CHeightMapCell, std::allocator<CHeightMapCell> >::_M_insert_overflow(CHeightMapCell *, CHeightMapCell const &, std::__false_type const &, unsigned int, bool);
