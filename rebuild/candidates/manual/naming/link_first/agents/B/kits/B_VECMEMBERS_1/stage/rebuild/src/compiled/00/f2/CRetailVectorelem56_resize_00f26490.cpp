// std::vector<CArenaCreatureDef>::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCArenaCreatureDef@@V?$allocator@VCArenaCreatureDef@@@std@@@std@@QAEXIABVCArenaCreatureDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F26490, 105 bytes, thiscall `ret 8`; speed mode.
// Identity: its caller std::vector<CArenaCreatureDef>::resize(n) 0x00F26250 fixes the element; both callees belong to the same vector.
// Callees: erase(first, last) 0x00F26500 and _M_fill_insert 0x00F26570, out of line.
// Form: explicit instantiation on stlport/fable_containers.h, as the landed 0x00466D9C.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CArenaCreatureDef.h"

template void std::vector<CArenaCreatureDef >::resize(std::vector<CArenaCreatureDef >::size_type, const CArenaCreatureDef&);
