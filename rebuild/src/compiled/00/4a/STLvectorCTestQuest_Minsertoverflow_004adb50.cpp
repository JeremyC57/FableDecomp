// Leaf: ?_M_insert_overflow@?$vector@VCTestQuest@@V?$allocator@VCTestQuest@@@std@@@std@@IAEXPAVCTestQuest@@ABV3@ABU__false_type@2@I_N@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CTestQuest.h"
template void std::vector<CTestQuest>::_M_insert_overflow(CTestQuest*, const CTestQuest&, const std::__false_type&, unsigned int, bool);
