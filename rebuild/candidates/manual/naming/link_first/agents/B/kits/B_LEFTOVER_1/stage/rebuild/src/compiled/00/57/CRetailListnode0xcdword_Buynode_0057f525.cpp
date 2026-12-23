// std::list<const CThingAICreature*>::_M_create_node(const CThingAICreature* const& x) -- STLport 4.6 _list.h: allocates a 12-byte node and copies the pointer
// Leaf: ?_M_create_node@?$list@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@IAEPAU?$_List_node@PBVCThingAICreature@@@2@ABQBVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057F525, 26 bytes, `ret 4`. Its one caller is list<const CThingAICreature*>::insert 0x0057FE01.
#pragma optimize("s", on)
#include <new>
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include "stlport/fable_containers.h"
class CThingAICreature;
template std::_List_node<const CThingAICreature*>* std::list<const CThingAICreature*>::_M_create_node(const CThingAICreature* const&);
