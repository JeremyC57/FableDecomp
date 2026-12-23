// std::vector<C3DQuad2>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@VC3DQuad2@@V?$allocator@VC3DQuad2@@@std@@@std@@IAEXPAVC3DQuad2@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE6A70, 259 bytes, thiscall `ret 14h`.
// Identity (proven): called from _M_fill_insert 0x00AE6E60 of vector<C3DQuad2>, which resize 0x00AE7AA0 (FableWin.pdb) calls.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/C3DQuad2.h; it had a vector of its own.
#include "stlport/fable_containers.h"
#include "engine/C3DQuad2.h"
template void std::vector<C3DQuad2, std::allocator<C3DQuad2> >::_M_insert_overflow(C3DQuad2 *, C3DQuad2 const &, std::__false_type const &, unsigned int, bool);
