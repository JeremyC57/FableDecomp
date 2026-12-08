// std::list<CThingAICreature*>::push_back(CThingAICreature* const& x) -- STLport push_back: insert(end(), x) (malloc a node, copy the element, link it before the sentinel)
// Leaf: ?push_back@?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@QAEXABQAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AC4B0, 45 bytes, thiscall `ret 4`.
// NFB11 run b12a12 (acctB_b12a12): element CThingAICreature* (FableWin.pdb list<CThingAICreature*>::push_back, one PDB; the call site in
//   0x00502E90 pushes a villager onto the work-place list where FableWin calls it). Moved off the local STLport model onto
//   stlport/fable_containers.h (FABLE_RETAIL_STLP_LIST + FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE), explicit instantiation.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#include "stlport/fable_containers.h"
class CThingAICreature;
template void std::list<CThingAICreature*, std::allocator<CThingAICreature*> >::push_back(CThingAICreature* const&);
