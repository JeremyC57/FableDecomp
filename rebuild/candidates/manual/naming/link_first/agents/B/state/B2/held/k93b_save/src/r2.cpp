// Leaf: ?resize@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@QAEXIABV?$CCountedPointer@VCEngineSceneGrid@@@@@Z
#include "rebuild_abi.h"
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CEngineSceneGrid;
template void std::vector<CCountedPointer<CEngineSceneGrid>, std::allocator<CCountedPointer<CEngineSceneGrid> > >::resize(unsigned int, CCountedPointer<CEngineSceneGrid> const &);
