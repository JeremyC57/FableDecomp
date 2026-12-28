// std::_List_base<CAnimSet, std::allocator<CAnimSet> >::clear() -- STLport 4.6 _list.c: destroy every CAnimSet (its two vectors), free the node, relink the header
// Leaf: ?clear@?$_List_base@VCAnimSet@@V?$allocator@VCAnimSet@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070B8A0.
// Identity: the clear of CAnimateThing's animation-set lists; the landed 0x0070BA90 (~CAnimateThing), 0x0070E710 and 0x0070E8B0 (Update) bind this name here,
//   0x0070D510 (ClearCombinationAnims) and 0x0070EC30 (ClearAllAnims) call it on the list members that Ego_r.pdb names.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CAnimSet.h"

template void std::_List_base<CAnimSet, std::allocator<CAnimSet> >::clear();
