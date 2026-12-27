// std::_List_base<std::vector<const CSteeringAgent*>*>::~_List_base() -- frees all nodes, then the sentinel node
// Leaf: ??1?$_List_base@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@V?$allocator@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A47EF0, 62 bytes.
// Name: STLport 4.6; the exit destructor 0x0122AAA0 jumps here for the static std::list<std::vector<const CSteeringAgent*>*> CNavigatorExternalInterface::AgentLists 0x013D2834.
// Model: the shared stlport/fable_containers.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_LIST
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"

class CSteeringAgent;
template std::_List_base<std::vector<const CSteeringAgent*>*, std::allocator<std::vector<const CSteeringAgent*>*> >::~_List_base();
