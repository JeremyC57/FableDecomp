// Flags: /O2 /Oy /W3
// Leaf: ??0CNavRegion@@QAE@ABV0@@Z
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavRegion.h"
// CNavQuadTree::SetUpRegions appends a temporary with this original list operation.
template void std::list<CNavRegion>::push_back(const CNavRegion&);
