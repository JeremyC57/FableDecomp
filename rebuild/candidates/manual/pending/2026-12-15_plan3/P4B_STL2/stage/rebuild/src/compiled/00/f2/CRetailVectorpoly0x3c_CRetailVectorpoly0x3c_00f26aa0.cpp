// Leaf: ?_M_clear@?$vector@VCArenaWaveDef@@V?$allocator@VCArenaWaveDef@@@std@@@std@@IAEXXZ
// 0x00F26AA0 std::vector<CArenaWaveDef >::_M_clear (STLport 4.6.2 _vector.h, protected): it destroys [_M_start, _M_finish) front to back, then frees the block through the allocator when _M_start is non-null.
// Port (P4B_STL2, PLAN4 rulings C6-R1 / C6-R2 / C5-R1): the row-local stand-in model is replaced by the explicit instantiation on
//   the unmodified shared stlport/fable_containers.h (FABLE_RETAIL_DEF_CLASS_BASE); element type CArenaWaveDef from the callers
//   (census canonical spelling). LEAFEQ PASS against HEAD (same bytes and relocations under the respell map), 0 gained NEQ.
//   Was ??1CRetailVector_poly0x3c@@QAE@XZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CArenaWaveDef.h"

template void std::vector<CArenaWaveDef >::_M_clear();
