// std::vector<C4DVector>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@VC4DVector@@V?$allocator@VC4DVector@@@std@@@std@@IAEXPAVC4DVector@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0098D240, thiscall `ret 14h`.
// Identity (proven): called by push_back 0x0098D820 of the same vector, which SetPixelShaderConstant 0x0098B390 uses; 16-byte elements.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x0098BF70, __uninitialized_fill_n 0x0098BFB0.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/C4DVector.h; it had a vector of its own.
#include "stlport/fable_containers.h"
#include "engine/C4DVector.h"
template void std::vector<C4DVector, std::allocator<C4DVector> >::_M_insert_overflow(C4DVector *, C4DVector const &, std::__false_type const &, unsigned int, bool);
