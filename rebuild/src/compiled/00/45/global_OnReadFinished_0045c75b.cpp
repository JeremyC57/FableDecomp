// Leaf: ?_M_clear@?$vector@W4ECreatureGeneratorGenerateType@@V?$allocator@W4ECreatureGeneratorGenerateType@@@std@@@std@@IAEXXZ
// 0x0045C75B std::vector<ECreatureGeneratorGenerateType >::_M_clear (STLport 4.6.2 _vector.h, protected): the element needs no destructor, so it frees the block through the allocator when _M_start is non-null.
// Port (P4B_STL2, PLAN4 rulings C6-R1 / C6-R2 / C5-R1): the row-local stand-in model is replaced by the explicit instantiation on
//   the unmodified shared stlport/fable_containers.h (no opt-in); element type ECreatureGeneratorGenerateType from the callers
//   (census canonical spelling). LEAFEQ PASS against HEAD (same bytes and relocations under the respell map), 0 gained NEQ.
//   Was ?OnReadFinished_0045c75b@@YIXPAUCActiveFile@@@Z.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureGenerationFamilyDef.h"

template void std::vector<ECreatureGeneratorGenerateType >::_M_clear();
