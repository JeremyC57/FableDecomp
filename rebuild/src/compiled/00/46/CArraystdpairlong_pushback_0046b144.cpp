// std::vector<CAtmosBankEntry>::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCAtmosBankEntry@@V?$allocator@VCAtmosBankEntry@@@std@@@std@@QAEXIABVCAtmosBankEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046B144, 62 bytes, thiscall `ret 8`; size-optimised TU.
// Identity: its caller GFSerialiseVectorBinaryIn<CAtmosBankEntry> 0x0046B03A fixes the element; both callees belong to the same vector.
// Callees: erase(first, last) 0x0046B182 and _M_fill_insert 0x0046B1B8, out of line.
// Form: explicit instantiation on stlport/fable_containers.h, as the landed 0x00466D9C.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSoundDef.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<CAtmosBankEntry >::resize(std::vector<CAtmosBankEntry >::size_type, const CAtmosBankEntry&);
