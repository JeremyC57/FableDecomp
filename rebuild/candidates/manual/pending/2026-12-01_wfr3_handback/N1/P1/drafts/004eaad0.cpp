// std::vector<CPrizeScoreDef>::operator=(const vector&) -- STLport 4.6 _vector.c copy assignment (PROBE: header form)
// Leaf: ??4?$vector@VCPrizeScoreDef@@V?$allocator@VCPrizeScoreDef@@@std@@@std@@QAEAAV01@ABV01@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CPrizeScoreDef.h"

template std::vector<CPrizeScoreDef>& std::vector<CPrizeScoreDef>::operator=(const std::vector<CPrizeScoreDef>&);
