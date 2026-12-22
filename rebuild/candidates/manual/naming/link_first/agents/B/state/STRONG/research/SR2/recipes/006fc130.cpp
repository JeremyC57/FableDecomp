// Leaf: ?_M_insert_overflow@?$vector@U?$pair@VCCharString@@M@std@@V?$allocator@U?$pair@VCCharString@@M@std@@@2@@std@@IAEXPAU?$pair@VCCharString@@M@2@ABU32@ABU__false_type@2@I_N@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<CCharString, float> >::_M_insert_overflow(std::pair<CCharString, float>*, const std::pair<CCharString, float>&, const std::__false_type&, unsigned int, bool);
