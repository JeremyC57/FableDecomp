// Leaf: ?push_back@
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CRegion;
template void std::vector<std::pair<const CRegion*, C3DVector> >::push_back(const std::pair<const CRegion*, C3DVector>&);
