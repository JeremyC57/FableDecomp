// Leaf: ?_M_insert_overflow@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@IAEXPAU?$pair@KVCAnimationEntry@@@2@ABU32@ABU__false_type@2@I_N@Z
// 005e31f0 Row005e31f0::vector<Element>::_M_insert_overflow (STLport; catalog: CTargetPointVector_ReserveAndCopy, but element is 20 bytes, CTargetPoint is 28)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;

template void std::vector<CEntryPair>::_M_insert_overflow(CEntryPair*, const CEntryPair&, const std::__false_type&, unsigned int, bool);
