// Leaf: ?_M_insert_overflow@?$vector@VCTestQuest@@V?$allocator@VCTestQuest@@@std@@@std@@IAEXPAVCTestQuest@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTestQuest.h"
template void std::vector<CTestQuest, std::allocator<CTestQuest> >::_M_insert_overflow(CTestQuest *, CTestQuest const &, std::__false_type const &, unsigned int, bool);
