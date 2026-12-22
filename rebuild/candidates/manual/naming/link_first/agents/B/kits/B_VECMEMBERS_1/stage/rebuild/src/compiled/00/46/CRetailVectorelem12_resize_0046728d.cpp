// std::vector<CBrainBehaviour>::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCBrainBehaviour@@V?$allocator@VCBrainBehaviour@@@std@@@std@@QAEXIABVCBrainBehaviour@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046728D, 73 bytes, thiscall `ret 8`; size-optimised TU.
// Identity: its caller GFSerialiseVectorBinaryIn<CBrainBehaviour> 0x0046712B fixes the element; both callees belong to the same vector.
// Callees: erase(first, last) 0x004672D6 and _M_fill_insert 0x0046730F, out of line.
// Form: explicit instantiation on stlport/fable_containers.h, as the landed 0x00466D9C.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBrainBehaviour.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<CBrainBehaviour >::resize(std::vector<CBrainBehaviour >::size_type, const CBrainBehaviour&);
