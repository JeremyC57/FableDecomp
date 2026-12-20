// std::list<CCharString>::push_back(const CCharString&) -- append a copy of the string at the end
// Leaf: ?push_back@?$list@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075F660, 51 bytes, thiscall `ret 4`.
// Name (LF6 link-first, 2026-12-19): the Ego_r.pdb + FableWin.pdb spelling above; the retail caller 0x0075D580 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x0075D580). Was a local STLport stand-in model with a made-up template spelling.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A, as the landed 0x00ADCE10), pick-any like every
//   other instance; its inline callees (insert, end, _M_create_node) stay pick-any COMDATs of this TU.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"

template void std::list<CCharString>::push_back(const CCharString&);
