// std::list<const CThingAICreature*>::insert(iterator position, const CThingAICreature* const& x) -- STLport 4.6 _list.h
// Leaf: ?insert@?$list@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@QAE?AU?$_List_iterator@PBVCThingAICreature@@U?$_Nonconst_traits@PBVCThingAICreature@@@std@@@2@U32@ABQBVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057FE01, 37 bytes, `ret 0Ch`; size-optimised TU.
// Identity: creates the node with list<const CThingAICreature*>::_M_create_node 0x0057F525 and links it before the position; its one caller is
//   list<const CThingAICreature*>::push_back 0x005805C9.
#include <new>
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
class CThingAICreature;
typedef std::list<const CThingAICreature*> TWifeList;
template TWifeList::iterator TWifeList::insert(TWifeList::iterator, const CThingAICreature* const&);
