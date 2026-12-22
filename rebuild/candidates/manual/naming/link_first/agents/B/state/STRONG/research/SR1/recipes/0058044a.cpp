// Leaf: ?_M_insert_overflow@
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_COPY_CTOR_BODY
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
template void std::vector<CHeroMarriageInfo >::_M_insert_overflow(CHeroMarriageInfo*, const CHeroMarriageInfo&, const std::__false_type&, unsigned int, bool);
