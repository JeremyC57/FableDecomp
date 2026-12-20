// std::list<CReactionMatch*>::push_back(CReactionMatch* const&) -- append the pointer at the end
// Leaf: ?push_back@?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@QAEXABQAVCReactionMatch@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067BCC0, 45 bytes, thiscall `ret 4`.
// Name (LF6 link-first, 2026-12-19): the FableWin.pdb (one PDB set) spelling above; the retail caller 0x006782B0 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x006782B0). Was a local STLport stand-in model with a made-up template spelling.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A, as the landed 0x00ADCE10), pick-any like every
//   other instance; its inline callees (insert, end, _M_create_node) stay pick-any COMDATs of this TU.
#include "stlport/fable_containers.h"
class CReactionMatch;

template void std::list<CReactionMatch*>::push_back(CReactionMatch* const&);
