// std::vector<CReverbEnvironmentEntry>::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@QAEXIABVCReverbEnvironmentEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046BF98, 72 bytes, thiscall `ret 8`; size-optimised TU.
// Identity: its caller std::vector<CReverbEnvironmentEntry>::resize(n) 0x0046BF72 fixes the element; both callees belong to the same vector.
// Callees: erase(first, last) 0x0046BFE0 and _M_fill_insert 0x0046C022, out of line.
// Form: explicit instantiation on stlport/fable_containers.h, as the landed 0x00466D9C.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSoundDef.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<CReverbEnvironmentEntry >::resize(std::vector<CReverbEnvironmentEntry >::size_type, const CReverbEnvironmentEntry&);
