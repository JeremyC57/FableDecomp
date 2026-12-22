// std::vector<CHeroSoulsWaveDef>::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCHeroSoulsWaveDef@@V?$allocator@VCHeroSoulsWaveDef@@@std@@@std@@QAEXIABVCHeroSoulsWaveDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F28870, 105 bytes, thiscall `ret 8`; speed mode.
// Identity: its caller std::vector<CHeroSoulsWaveDef>::resize(n) 0x00F28810 fixes the element; both callees belong to the same vector.
// Callees: erase(first, last) 0x00F288E0 and _M_fill_insert 0x00F28990, out of line.
// Form: explicit instantiation on stlport/fable_containers.h, as the landed 0x00466D9C.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroSoulsWaveDef.h"

template void std::vector<CHeroSoulsWaveDef >::resize(std::vector<CHeroSoulsWaveDef >::size_type, const CHeroSoulsWaveDef&);
