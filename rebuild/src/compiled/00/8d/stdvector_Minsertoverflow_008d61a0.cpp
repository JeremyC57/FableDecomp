// 008d61a0 std::vector<std::pair<CThing*,CTCSolidToThing*> >::_M_insert_overflow
// Flags: /Gr
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@PAVCThing@@PAVCTCSolidToThing@@@std@@V?$allocator@U?$pair@PAVCThing@@PAVCTCSolidToThing@@@std@@@2@@std@@IAEXPAU?$pair@PAVCThing@@PAVCTCSolidToThing@@@2@ABU32@ABU__false_type@2@I_N@Z
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CThing;
class CTCSolidToThing;
template void std::vector<std::pair<CThing*,CTCSolidToThing*> >::_M_insert_overflow(iterator,const std::pair<CThing*,CTCSolidToThing*>&, const std::__false_type&,size_type,bool);
