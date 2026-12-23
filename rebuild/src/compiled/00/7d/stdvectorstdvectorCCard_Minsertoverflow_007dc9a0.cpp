// std::vector<std::vector<CCard*>>::_M_insert_overflow(pointer position, const value_type& x, const __false_type&, size_type fill_len, bool atend) -- STLport growth insert: allocate size + max(size, fill_len) elements, copy the head, x (once, or fill_len times) and the tail unless atend, destroy and free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@V?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@V?$allocator@V?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@@2@@std@@IAEXPAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@2@ABV32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007dc9a0, 203 bytes, thiscall, `ret 14h` (five arguments).
// Identity (proven): bound (reloc_bindings) ?_M_insert_overflow@?$vector@V?$vector@PAVCCard@@@std@@@std@@...; its element copy is the bound vector<CCard*> copy constructor 0x007DC350; callers the CTCTavernGame card code 0x007DB2E0, the landed push_back 0x007DCAD0 and insert 0x007DCB10 of vector<vector<CCard*> >.
// Callees: malloc 0x00BFEA0E; __uninitialized_copy 0x007DC500 (head and tail) and __uninitialized_fill_n 0x007DC580 (both
//   __fastcall); the element copy constructor 0x007DC350 (the single x); vector::_M_clear 0x007DC930 (thiscall).
// Shape (family L065): STLport 4.6 vector.c verbatim (no EH) with every copy loop out of line (same-TU noinline bodies,
//   their tags homed on the atend slot) and the element-destroying _M_clear out of line.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
class CCard;

template void std::vector<std::vector<CCard*> >::_M_insert_overflow(std::vector<CCard*>*, const std::vector<CCard*>&, const std::__false_type&, unsigned int, bool);
