// std::vector<CThingAICreature*>::vector(const vector&) -- copy constructor
// Leaf: ??0?$vector@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00514350, 95 bytes.
// Name (LF6 link-first, 2026-12-19): the FableWin.pdb (one PDB set) spelling above; the retail caller 0x00502E90 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x00502E90). Was the vector copy constructor over the placeholder element CUnprovenElement_00514350.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A), pick-any like every other instance.
#include "stlport/fable_containers.h"
class CThingAICreature;

template std::vector<CThingAICreature*>::vector(const std::vector<CThingAICreature*>&);
