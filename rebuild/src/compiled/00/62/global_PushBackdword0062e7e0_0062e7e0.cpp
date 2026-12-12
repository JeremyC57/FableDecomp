// Leaf: ?push_back@?$vector@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@QAEXABQAVCThingMarker@@@Z
// The shuffled_markers local in tc_dummy_villager.obj is std::vector<CThingMarker*>.
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#include "stlport/fable_containers.h"

class CThingMarker;
template void std::vector<CThingMarker*>::push_back(CThingMarker* const& marker);
