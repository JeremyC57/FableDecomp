// std::vector<NUISystem::CMenuEntry*>::vector(const vector&) -- copy constructor
// Leaf: ??0?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056D490, 95 bytes.
// Name (LF6 link-first, 2026-12-19): the Ego_r.pdb + FableWin.pdb spelling above; the retail caller 0x0056AD40 binds this address under it (link
//   probe wrong binding: it bound the pick-any copy in 0x0056AD40; reloc_bindings witness 0x0056DEB0). Was the copy constructor over the made-up
//   element CQuestMenuEntry_0056d490*.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A), pick-any like every other instance.
#include "stlport/fable_containers.h"
namespace NUISystem { class CMenuEntry; }

template std::vector<NUISystem::CMenuEntry*>::vector(const std::vector<NUISystem::CMenuEntry*>&);
