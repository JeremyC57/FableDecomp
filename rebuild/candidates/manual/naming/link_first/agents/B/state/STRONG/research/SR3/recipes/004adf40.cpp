// Leaf: ?push_back@?$vector@VCTestQuest@@V?$allocator@VCTestQuest@@@std@@@std@@QAEXABVCTestQuest@@@Z
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CTestQuest.h"
template void std::vector<CTestQuest>::push_back(const CTestQuest&);
