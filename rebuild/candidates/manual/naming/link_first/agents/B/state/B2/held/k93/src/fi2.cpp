// Leaf: x
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "rebuild_abi.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CEngineSceneGrid;
template void std::vector<CCountedPointer<CEngineSceneGrid>, std::allocator<CCountedPointer<CEngineSceneGrid> > >::_M_fill_insert(CCountedPointer<CEngineSceneGrid> *, unsigned int, CCountedPointer<CEngineSceneGrid> const &);
