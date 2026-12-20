// std::list<CAnimSet>::push_back(const CAnimSet&) -- append a copy of the animation set at the end
// Leaf: ?push_back@?$list@VCAnimSet@@V?$allocator@VCAnimSet@@@std@@@std@@QAEXABVCAnimSet@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00711A10, 51 bytes, thiscall, `ret 4`.
// Name (LF6 link-first, 2026-12-19): the FableWin.pdb (one PDB set) spelling above; the retail caller 0x0070D580 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x0070D580). Was a local STLport stand-in model with a made-up template spelling.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A, as the landed 0x00ADCE10), pick-any like every
//   other instance; its inline callees (insert, end, _M_create_node) stay pick-any COMDATs of this TU.
#include "engine/CAnimSet.h"
#include "stlport/fable_containers.h"

template void std::list<CAnimSet>::push_back(const CAnimSet&);
