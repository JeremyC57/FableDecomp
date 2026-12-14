// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCSpawnedFuncBase@@@@V?$allocator@V?$CCountedPointer@VCSpawnedFuncBase@@@@@std@@@std@@QAEXXZ
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/fable_nscript_forward.h"
#include "stlport/fable_containers.h"
class CActiveEntityScriptBase;

typedef std::_List_base<CCountedPointer<CSpawnedFuncBase>, std::allocator<CCountedPointer<CSpawnedFuncBase> > > Entries;
template void Entries::clear();
