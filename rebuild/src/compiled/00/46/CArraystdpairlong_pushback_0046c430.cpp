// std::vector<CObjectFamilyEntry>::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCObjectFamilyEntry@@V?$allocator@VCObjectFamilyEntry@@@std@@@std@@QAEXIABVCObjectFamilyEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046C430, 62 bytes, thiscall `ret 8`; size-optimised TU.
// Identity: its caller GFSerialiseVectorBinaryIn<CObjectFamilyEntry> 0x0046C31C fixes the element; both callees belong to the same vector.
// Callees: erase(first, last) 0x0046C46E and _M_fill_insert 0x0046C4A4, out of line.
// Form: explicit instantiation on stlport/fable_containers.h, as the landed 0x00466D9C.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CObjectFamilyDef.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<CObjectFamilyEntry >::resize(std::vector<CObjectFamilyEntry >::size_type, const CObjectFamilyEntry&);
