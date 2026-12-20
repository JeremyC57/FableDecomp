#include "rebuild_abi.h"
// Leaf: ?_M_insert_overflow@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCEngineSceneGrid@@@@ABV3@ABU__false_type@2@I_N@Z
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CEngineSceneGrid;

template void std::vector<CCountedPointer<CEngineSceneGrid>, std::allocator<CCountedPointer<CEngineSceneGrid> > >::_M_insert_overflow(CCountedPointer<CEngineSceneGrid> *, CCountedPointer<CEngineSceneGrid> const &, std::__false_type const &, unsigned int, bool);
