// std::list<CTCBase*>::push_back(CTCBase* const&) -- append the pointer at the end
// Leaf: ?push_back@?$list@PAVCTCBase@@V?$allocator@PAVCTCBase@@@std@@@std@@QAEXABQAVCTCBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CC820, length 45 bytes, `ret 4`.
// Name (LF6 link-first, 2026-12-19): the FableWin.pdb (one PDB set) spelling above; the retail caller 0x004C9D60 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x004C9D60). Was a local STLport stand-in model with a made-up template spelling.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A, as the landed 0x00ADCE10), pick-any like every
//   other instance; its inline callees (insert, end, _M_create_node) stay pick-any COMDATs of this TU.
#include "stlport/fable_containers.h"
class CTCBase;

template void std::list<CTCBase*>::push_back(CTCBase* const&);
