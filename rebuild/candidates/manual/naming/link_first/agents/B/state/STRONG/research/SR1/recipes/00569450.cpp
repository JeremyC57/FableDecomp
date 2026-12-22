// Leaf: ?_M_insert_overflow@
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<float, CWideString> >::_M_insert_overflow(std::pair<float, CWideString>*, const std::pair<float, CWideString>&, const std::__false_type&, unsigned int, bool);
