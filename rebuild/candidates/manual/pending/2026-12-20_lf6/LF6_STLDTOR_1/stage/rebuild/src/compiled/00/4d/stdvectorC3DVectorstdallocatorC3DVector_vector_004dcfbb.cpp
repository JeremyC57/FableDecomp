// std::vector<C3DVector>::~vector() -- free the storage
// Leaf: ??1?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DCFBB, 14 bytes.
// Name (LF6 link-first, 2026-12-19): the FableWin.pdb (one PDB set) spelling above; the retail caller 0x004E3325 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x004E3325). Was the made-up CFirstMemberOwner_004dcfbb::ReleaseFirstMember.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A), pick-any like every other instance.
#pragma optimize("s", on)
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"

template std::vector<C3DVector>::~vector();
