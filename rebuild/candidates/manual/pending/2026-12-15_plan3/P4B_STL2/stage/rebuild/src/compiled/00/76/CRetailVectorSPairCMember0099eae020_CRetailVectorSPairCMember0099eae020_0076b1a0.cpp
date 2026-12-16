// Leaf: ?_M_clear@?$vector@UParticleAndEndPoints@@V?$allocator@UParticleAndEndPoints@@@std@@@std@@IAEXXZ
// 0x0076B1A0 std::vector<ParticleAndEndPoints >::_M_clear (STLport 4.6.2 _vector.h, protected): it destroys [_M_start, _M_finish) front to back, then frees the block through the allocator when _M_start is non-null.
// Port (P4B_STL2, PLAN4 rulings C6-R1 / C6-R2 / C5-R1): the row-local stand-in model is replaced by the explicit instantiation on
//   the unmodified shared stlport/fable_containers.h (no opt-in); element type ParticleAndEndPoints from the callers
//   (census canonical spelling). LEAFEQ PASS against HEAD (same bytes and relocations under the respell map), 0 gained NEQ.
//   Was ??1CRetailVector_SPairCMember_0099eae020@@QAE@XZ.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/ParticleAndEndPoints.h"

template void std::vector<ParticleAndEndPoints >::_M_clear();
