// Leaf: ?_M_fill_insert@?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@IAEXPAV?$CDefPointer@$$CBVCThingBaseDef@@@@IABV3@@Z
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
template void std::vector<CDefPointer<CThingBaseDef const>, std::allocator<CDefPointer<CThingBaseDef const> > >::_M_fill_insert(CDefPointer<CThingBaseDef const> *, unsigned int, CDefPointer<CThingBaseDef const> const &);
