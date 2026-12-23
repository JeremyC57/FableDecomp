// std::vector<CActionInputControl>::_M_fill_insert(position, n, x) -- STLport 4.6 _vector.c: insert n copies of x at position: slide the tail inside the spare room, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCActionInputControl@@V?$allocator@VCActionInputControl@@@std@@@std@@QAEXPAVCActionInputControl@@IABV3@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00411DB0, 339 bytes, thiscall `ret 0Ch`.
// Identity (proven): 28-byte elements; called by resize 0x004129F0 of vector<CActionInputControl>, landed under that name.
// Callees: __uninitialized_copy 0x0040FF80, __copy_backward 0x0040EB60, fill 0x0040E9A0, __uninitialized_fill_n 0x0040EAC0, _M_insert_overflow 0x004117C0.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CActionInputControl.h; it had a vector of its own.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"
template void std::vector<CActionInputControl, std::allocator<CActionInputControl> >::_M_fill_insert(CActionInputControl *, unsigned int, CActionInputControl const &);
