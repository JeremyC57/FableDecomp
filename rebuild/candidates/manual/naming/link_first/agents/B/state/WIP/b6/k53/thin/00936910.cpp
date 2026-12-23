// std::_List_base<CThingDeadCreature*, std::allocator<CThingDeadCreature* > >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@PAVCThingDeadCreature@@V?$allocator@PAVCThingDeadCreature@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00936910, 62 bytes, thiscall.
// Element type: the local list of CAIStateGroup_MinionReactToCorpse::Update 0x00936C70, which calls it.
// Model: explicit instantiation of the shared header (as the landed 0x00436900).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingDeadCreature;
template std::_List_base<CThingDeadCreature*, std::allocator<CThingDeadCreature* > >::~_List_base();
