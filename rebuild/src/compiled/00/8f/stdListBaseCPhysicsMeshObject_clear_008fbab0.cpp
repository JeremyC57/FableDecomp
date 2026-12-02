// Leaf: ?clear@?$_List_base@VCPhysicsMeshObject@@V?$allocator@VCPhysicsMeshObject@@@std@@@std@@QAEXXZ
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CPhysicsMeshObject.h"

namespace std {
template void _List_base<CPhysicsMeshObject, allocator<CPhysicsMeshObject> >::clear();
}
