// std::vector<CArray<C2DLineF>>::_M_insert_overflow(pointer position, const value_type& x, const __false_type&, size_type fill_len, bool atend) -- STLport growth insert: allocate size + max(size, fill_len) elements, copy the head, x (once, or fill_len times) and the tail unless atend, destroy and free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@V?$CArray@VC2DLineF@@@@V?$allocator@V?$CArray@VC2DLineF@@@@@std@@@std@@IAEXPAV?$CArray@VC2DLineF@@@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00a75010, 203 bytes, thiscall, `ret 14h` (five arguments).
// Identity (proven): its caller, the fill insert 0x00A750E0, is bound ?_M_fill_insert@?$vector@V?$CArray@VC2DLineF@@@@...; the element copy is vector<C2DLineF>'s copy constructor 0x00514EB0 through CArray's implicit copy (bound only as stand-ins).
// Callees: malloc 0x00BFEA0E; __uninitialized_copy 0x00A74CA0 (head and tail) and __uninitialized_fill_n 0x00A74A20 (both
//   __fastcall); the element copy constructor 0x00514EB0 (the single x); vector::_M_clear 0x00A74F70 (thiscall).
// Shape (family L065): STLport 4.6 vector.c verbatim (no EH) with every copy loop out of line (the bodies of the shared header,
//   their tags homed on the atend slot) and the element-destroying _M_clear out of line.
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#include "engine/C2DLineF.h"
#include "engine/CArray.h"
template void std::vector<CArray<C2DLineF> >::_M_insert_overflow(CArray<C2DLineF>*, const CArray<C2DLineF>&, const std::__false_type&, unsigned int, bool);
