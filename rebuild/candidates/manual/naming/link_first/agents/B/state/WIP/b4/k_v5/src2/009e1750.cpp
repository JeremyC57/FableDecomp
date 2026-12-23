// Leaf: ?_M_insert_overflow@?$vector@VCQuickDrawTriInfo@@V?$allocator@VCQuickDrawTriInfo@@@std@@@std@@IAEXPAVCQuickDrawTriInfo@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CQuickDrawTriInfo.h"
template void std::vector<CQuickDrawTriInfo, std::allocator<CQuickDrawTriInfo> >::_M_insert_overflow(CQuickDrawTriInfo *, CQuickDrawTriInfo const &, std::__false_type const &, unsigned int, bool);
