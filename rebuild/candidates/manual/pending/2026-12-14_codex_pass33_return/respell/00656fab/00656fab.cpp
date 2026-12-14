// Leaf: ?resize@?$vector@VC2DCoordI@@V?$allocator@VC2DCoordI@@@std@@@std@@QAEXIABVC2DCoordI@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#pragma optimize("s", on)
#include "engine/C2DCoordI.h"
#include "stlport/fable_containers.h"

template void std::vector<C2DCoordI>::resize(unsigned int,const C2DCoordI&);
