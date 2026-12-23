// std::vector<CPrizeScoreDef>::resize(unsigned int new_size, const CPrizeScoreDef& x) -- erase the tail past new_size, or fill-insert copies of x at the end
// Leaf: ?resize@?$vector@VCPrizeScoreDef@@V?$allocator@VCPrizeScoreDef@@@std@@@std@@QAEXIABVCPrizeScoreDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EDA6C, 75 bytes, `ret 8`. Caller: 0x004EDA32. Callees: erase(first, last) 0x004EDAB7, _M_fill_insert(pos, n, x) 0x004EDB3E.
// Name: STLport 4.6 _vector.h with the element type of its caller (48-byte elements: size() is a real signed idiv by 30h, size-optimised TU).
// Form: explicit instantiation of the shared header's body; end() and size() are read again on the insert branch.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPRIZESCOREDEF
#include "fable_string.h"
#include "engine/CPrizeScoreDef.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<CPrizeScoreDef>::resize(unsigned int, const CPrizeScoreDef&);
