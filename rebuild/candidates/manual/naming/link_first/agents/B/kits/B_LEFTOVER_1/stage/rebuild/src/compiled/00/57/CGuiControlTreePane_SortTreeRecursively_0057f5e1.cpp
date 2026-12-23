// std::_List_base<const CThingAICreature*>::clear() -- STLport 4.6 list clear: frees every node, then links the header node to itself
// Leaf: ?clear@?$_List_base@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057F5E1. Its one caller is CTCHeroStats::GetWivesInMarriageState 0x0057AE53, whose
//   parameter is a list<const CThingAICreature*> (Ego_r.pdb, FableWin.pdb).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingAICreature;
template void std::_List_base<const CThingAICreature*, std::allocator<const CThingAICreature*> >::clear();
