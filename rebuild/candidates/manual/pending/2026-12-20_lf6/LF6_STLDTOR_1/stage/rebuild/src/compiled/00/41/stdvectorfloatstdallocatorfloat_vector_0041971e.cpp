// std::vector<float>::~vector() -- free the storage
// Leaf: ??1?$vector@MV?$allocator@M@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041971E, 14 bytes.
// Name (LF6 link-first, 2026-12-19): the FableWin.pdb (one PDB set) spelling above; the retail caller 0x0043A570 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x0043A570). Was the made-up CFirstMemberOwner_0041971e::ReleaseFirstMember.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A), pick-any like every other instance.
#pragma optimize("s", on)
#include "stlport/fable_containers.h"

template std::vector<float>::~vector();
