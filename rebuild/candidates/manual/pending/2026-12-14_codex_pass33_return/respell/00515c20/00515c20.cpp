// Leaf: ?erase@?$vector@VC2DCoordI@@V?$allocator@VC2DCoordI@@@std@@@std@@QAEPAVC2DCoordI@@PAV3@0@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/C2DCoordI.h"
#include "stlport/fable_containers.h"

template C2DCoordI* std::vector<C2DCoordI>::erase(C2DCoordI*, C2DCoordI*);
