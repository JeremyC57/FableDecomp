// std::vector<CRegion>::insert(iterator __pos, size_type __n, const CRegion& __x) -- STLport 4.6 stl/_vector.h: `{ _M_fill_insert(__pos, __n, __x); }`, a tail jump
// Leaf: ?insert@?$vector@VCRegion@@V?$allocator@VCRegion@@@std@@@std@@QAEXPAVCRegion@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051D2D0, 5 bytes: `jmp 0x0051D0A0`.
// Callee: vector<CRegion>::_M_fill_insert 0x0051D0A0 (landed).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22   // insert(pos, n, x)
#include "stlport/fable_containers.h"
class CRegion;
template void std::vector<CRegion>::insert(CRegion*, unsigned int, const CRegion&);
