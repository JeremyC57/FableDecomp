// Leaf: ?_M_insert_overflow@
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CRegion;
template void std::vector<std::pair<const CRegion*, C3DVector> >::_M_insert_overflow(std::pair<const CRegion*, C3DVector>*, const std::pair<const CRegion*, C3DVector>&, const std::__false_type&, unsigned int, bool);
