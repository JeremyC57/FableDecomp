// std::vector<CCountedPointer<CEngineSceneGrid> >::resize(size_type) -- STLport 4.6 _vector.h: resize(n, T())
// Leaf: ?resize@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B982B0, 32 bytes, thiscall, `ret 4`.
// Callee: vector<CCountedPointer<CEngineSceneGrid> >::resize(size_type, const T&) 0x00B98170.
// Shape: the null temporary stands in the frame and its destructor is folded away, as the callee keeps no address of it.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR                                  // _M_fill_insert's body too
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_WRAPPER_EXPANSION_PASS27
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE                 // 0x00B98170, the body stays visible
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CEngineSceneGrid;
template void std::vector<CCountedPointer<CEngineSceneGrid> >::resize(unsigned int);
