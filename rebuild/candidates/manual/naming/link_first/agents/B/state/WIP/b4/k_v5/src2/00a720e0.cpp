// Leaf: ?_M_insert_overflow@?$vector@V?$pair@VCCharString@@VC3DDummyObject@@@std@@V?$allocator@V?$pair@VCCharString@@VC3DDummyObject@@@std@@@2@@std@@IAEXPAV?$pair@VCCharString@@VC3DDummyObject@@@2@ABV32@ABV__false_type@2@I_N@Z
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DDummyObject.h"
template void std::vector<std::pair<CCharString, C3DDummyObject>, std::allocator<std::pair<CCharString, C3DDummyObject> > >::_M_insert_overflow(std::pair<CCharString, C3DDummyObject> *, std::pair<CCharString, C3DDummyObject> const &, std::__false_type const &, unsigned int, bool);
