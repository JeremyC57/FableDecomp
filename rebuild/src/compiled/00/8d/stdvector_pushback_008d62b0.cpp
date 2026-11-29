// 008d62b0 std::vector<std::pair<CThing*,CTCSolidToThing*> >::push_back
// Flags: /Gr
// Leaf: ?push_back@?$vector@U?$pair@PAVCThing@@PAVCTCSolidToThing@@@std@@V?$allocator@U?$pair@PAVCThing@@PAVCTCSolidToThing@@@std@@@2@@std@@QAEXABU?$pair@PAVCThing@@PAVCTCSolidToThing@@@2@@Z
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CThing;
class CTCSolidToThing;
template void std::vector<std::pair<CThing*,CTCSolidToThing*> >::push_back(const std::pair<CThing*,CTCSolidToThing*>&);
