// std::vector<CPrizeScoreDef>::erase(iterator first, iterator last) -- STLport range erase (PROBE: header form)
// Leaf: ?erase@?$vector@VCPrizeScoreDef@@V?$allocator@VCPrizeScoreDef@@@std@@@std@@QAEPAVCPrizeScoreDef@@PAV3@0@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#include "stlport/fable_containers.h"
#include "engine/CPrizeScoreDef.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

template CPrizeScoreDef* std::vector<CPrizeScoreDef>::erase(CPrizeScoreDef*, CPrizeScoreDef*);
