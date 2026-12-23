// Leaf: ?push_back@?$vector@U?$pair@PBVCRegion@@VC3DVector@@@std@@V?$allocator@U?$pair@PBVCRegion@@VC3DVector@@@std@@@2@@std@@QAEXABU?$pair@PBVCRegion@@VC3DVector@@@2@@Z
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CRegion;
template void std::vector<std::pair<const CRegion*, C3DVector> >::push_back(const std::pair<const CRegion*, C3DVector>&);