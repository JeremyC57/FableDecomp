// std::vector<std::pair<const CRegion*, C3DVector> >::push_back -- STLport 4.6: append x, growing through _M_insert_overflow when full
// Leaf: ?push_back@?$vector@U?$pair@PBVCRegion@@VC3DVector@@@std@@V?$allocator@U?$pair@PBVCRegion@@VC3DVector@@@std@@@2@@std@@QAEXABU?$pair@PBVCRegion@@VC3DVector@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00581132, oracle length 56 bytes.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CRegion;
template void std::vector<std::pair<const CRegion*, C3DVector> >::push_back(const std::pair<const CRegion*, C3DVector>&);
