// std::list<std::pair<const CRegion*, const CRegion*> >::push_back(const value_type&) -- append the pair at the end
// Leaf: ?push_back@?$list@U?$pair@PBVCRegion@@PBV1@@std@@V?$allocator@U?$pair@PBVCRegion@@PBV1@@std@@@2@@std@@QAEXABU?$pair@PBVCRegion@@PBV1@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00617230, 53 bytes (+11 int3), thiscall `ret 4`.
// Name (LF6 link-first, 2026-12-19): the FableWin.pdb (one PDB set) spelling above; the retail caller 0x00606300 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x00606300). Was a local STLport stand-in model with a made-up template spelling.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A, as the landed 0x00ADCE10), pick-any like every
//   other instance; its inline callees (insert, end, _M_create_node) stay pick-any COMDATs of this TU.
#include "stlport/fable_containers.h"
class CRegion;

template void std::list<std::pair<const CRegion*, const CRegion*> >::push_back(const std::pair<const CRegion*, const CRegion*>&);
