// std::list<const CThingBuilding*>::~list() -- STLport 4.6: the empty body jumps to the base destructor
// Leaf: ??1?$list@PBVCThingBuilding@@V?$allocator@PBVCThingBuilding@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00616870, 5 bytes: `jmp 0x00615420` (~_List_base<const CThingBuilding*>). It stands between two list constructors
//   (0x00616850, 0x00616880); nothing calls it.
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY   // 0x00615420
#include "stlport/fable_containers.h"
class CThingBuilding;
template std::list<const CThingBuilding*>::~list();
