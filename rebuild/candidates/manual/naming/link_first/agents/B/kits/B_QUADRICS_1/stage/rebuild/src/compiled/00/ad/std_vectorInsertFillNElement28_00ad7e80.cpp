// 00ad7e80 std::vector<QuadricOptimiserInternals::CUniqueVertex>::_M_fill_insert (STLport)
// Leaf: ?_M_fill_insert@?$vector@VCUniqueVertex@QuadricOptimiserInternals@@V?$allocator@VCUniqueVertex@QuadricOptimiserInternals@@@std@@@std@@QAEXPAVCUniqueVertex@QuadricOptimiserInternals@@IABV34@@Z
// Layout: record flag0, set<long> A+4 and B+16; set Head0/Count4/Compare8 (12 bytes). Callee00ad3a10 allocates20-byte sentinel and copies tree;00ad4a70 destroys both sets.
#define FABLE_RETAIL_STLP_SET_COPY                         // 0x00AD3A10 is called
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#include "engine/QuadricOptimiserTypes.h"

template void std::vector<QuadricOptimiserInternals::CUniqueVertex>::_M_fill_insert(QuadricOptimiserInternals::CUniqueVertex*, unsigned int, const QuadricOptimiserInternals::CUniqueVertex&);
