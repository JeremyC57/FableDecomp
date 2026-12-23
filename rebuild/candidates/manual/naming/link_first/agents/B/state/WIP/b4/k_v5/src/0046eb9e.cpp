// Leaf: ??$_M_allocate_and_copy@PBVC2DVector@@@?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@IAEPAVC2DVector@@IPBV2@0@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
template C2DVector * std::vector<C2DVector, std::allocator<C2DVector> >::_M_allocate_and_copy<C2DVector const *>(unsigned int, C2DVector const *, C2DVector const *);
