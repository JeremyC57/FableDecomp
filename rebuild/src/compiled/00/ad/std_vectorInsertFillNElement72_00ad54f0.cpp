// 00ad54f0 std::vector<QuadricOptimiserInternals::COptimisedFace>::_M_fill_insert (STLport)
// Leaf: ?_M_fill_insert@?$vector@VCOptimisedFace@QuadricOptimiserInternals@@V?$allocator@VCOptimisedFace@QuadricOptimiserInternals@@@std@@@std@@QAEXPAVCOptimisedFace@QuadricOptimiserInternals@@IABV34@@Z
// Layout: oracle element stride 72 bytes and local copy/destruction call offsets; uncertain element identity.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#include "engine/QuadricOptimiserTypes.h"

extern template QuadricOptimiserInternals::COptimisedFace* __fastcall std::__copy_backward_ptrs(QuadricOptimiserInternals::COptimisedFace*, QuadricOptimiserInternals::COptimisedFace*, QuadricOptimiserInternals::COptimisedFace*, const std::__false_type&);   // 0x00AD19C0

template void std::vector<QuadricOptimiserInternals::COptimisedFace>::_M_fill_insert(QuadricOptimiserInternals::COptimisedFace*, unsigned int, const QuadricOptimiserInternals::COptimisedFace&);
