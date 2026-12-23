// Leaf: ?_M_fill_insert@
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR_BODY
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
template void std::vector<CHeroMarriageInfo >::_M_fill_insert(CHeroMarriageInfo*, unsigned int, const CHeroMarriageInfo&);
