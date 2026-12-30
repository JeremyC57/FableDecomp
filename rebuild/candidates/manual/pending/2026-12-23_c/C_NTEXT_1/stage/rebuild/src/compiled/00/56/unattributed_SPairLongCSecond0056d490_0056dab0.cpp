// std::pair<const long, vector<NUISystem::CMenuEntry*> >::pair(const pair<long, vector<NUISystem::CMenuEntry*> >&) -- copies the number and the vector
// Leaf: ??$?0JV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@QAE@ABU?$pair@JV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@1@@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056DAB0, 29 bytes.
// Body: the shared template of stlport/fable_containers.h, instantiated on the proven types.
#include "stlport/fable_containers.h"
namespace NUISystem { class CMenuEntry; }
template std::pair<long const, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > >::pair(std::pair<long, std::vector<NUISystem::CMenuEntry *, std::allocator<NUISystem::CMenuEntry *> > > const &);
