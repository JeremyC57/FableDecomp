// std::vector<CEngineLocalDetailObjectDef>::resize(unsigned int new_size, const CEngineLocalDetailObjectDef& x) -- erase the tail past new_size, or fill-insert copies of x at the end
// Leaf: ?resize@?$vector@VCEngineLocalDetailObjectDef@@V?$allocator@VCEngineLocalDetailObjectDef@@@std@@@std@@QAEXIABVCEngineLocalDetailObjectDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00477DEA, 76 bytes, `ret 8`. Caller: 0x00477CD2. Callees: erase(first, last) 0x00477E36, _M_fill_insert(pos, n, x) 0x00477E8E.
// Name: STLport 4.6 _vector.h with the element type of its caller (136-byte elements: size() is a real signed idiv by 88h, held in edi for both divisions, size-optimised TU).
// Form: explicit instantiation of the shared header's body; end() and size() are read again on the insert branch.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINELOCALDETAILOBJECTDEF
#include "fable_string.h"
#include "engine/CEngineLocalDetailObjectDef.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<CEngineLocalDetailObjectDef>::resize(unsigned int, const CEngineLocalDetailObjectDef&);
