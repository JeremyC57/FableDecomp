// Leaf: ?reserve@?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@QAEXI@Z
// Flags: /O2 /Oy /W3 
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_containers.h"
namespace std { template void vector<NGraphicAppearance::CMeshInfo>::reserve(unsigned int); }
