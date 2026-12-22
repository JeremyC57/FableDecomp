// std::vector<CHeroMarriageInfo>::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXIABVCHeroMarriageInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005811F1, 73 bytes, thiscall `ret 8`; size-optimised TU.
// Identity: its caller std::vector<CHeroMarriageInfo>::resize(n) 0x00581284 fixes the element; both callees belong to the same vector.
// Callees: erase(first, last) 0x0058034C and _M_fill_insert 0x00580928, out of line.
// Form: explicit instantiation on stlport/fable_containers.h, as the landed 0x00466D9C.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<CHeroMarriageInfo >::resize(std::vector<CHeroMarriageInfo >::size_type, const CHeroMarriageInfo&);
