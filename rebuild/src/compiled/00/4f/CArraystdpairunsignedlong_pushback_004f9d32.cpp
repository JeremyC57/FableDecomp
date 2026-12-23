// std::vector<CCardPositionsDef>::resize(unsigned int new_size, const CCardPositionsDef& x) -- erase the tail past new_size, or fill-insert copies of x at the end
// Leaf: ?resize@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@QAEXIABVCCardPositionsDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F9D32, 73 bytes, `ret 8`. Caller: 0x004F9C07. Callees: erase(first, last) 0x004F9D7B, _M_fill_insert(pos, n, x) 0x004F9DF8.
// Name: STLport 4.6 _vector.h with the element type of its caller (72-byte elements: size() is a real signed idiv by 48h, size-optimised TU).
// Form: explicit instantiation of the shared header's body; end() and size() are read again on the insert branch.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARDPOSITIONSDEF
#include "fable_string.h"
#include "engine/CCardPositionsDef.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<CCardPositionsDef>::resize(unsigned int, const CCardPositionsDef&);
