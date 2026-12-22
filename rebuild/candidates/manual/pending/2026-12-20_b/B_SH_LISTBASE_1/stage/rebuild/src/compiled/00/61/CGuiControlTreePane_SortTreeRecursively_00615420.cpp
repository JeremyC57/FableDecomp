// std::_List_base<const CThingBuilding*, std::allocator<const CThingBuilding*> >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@PBVCThingBuilding@@V?$allocator@PBVCThingBuilding@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00615420, 62 bytes, thiscall. The 5-byte jump to it at 0x00616870 is ~list.
// Element type: retail 0x00877690 fills this list through CTools::GetThingsOfType<CThingBuilding> 0x00878390 and destroys it here.
// Model: explicit instantiation of the shared header (as the landed 0x006F09D0).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingBuilding;
template std::_List_base<const CThingBuilding*, std::allocator<const CThingBuilding*> >::~_List_base();
