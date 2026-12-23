// std::vector<CActionInputControl>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@VCActionInputControl@@V?$allocator@VCActionInputControl@@@std@@@std@@IAEXPAVCActionInputControl@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004117C0, 241 bytes, thiscall `ret 14h`.
// Identity (proven): its one caller is _M_fill_insert 0x00411DB0 of vector<CActionInputControl>, which resize 0x004129F0 calls; 28-byte elements.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x0040FF80, __uninitialized_fill_n 0x0040EAC0.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CActionInputControl.h; it had a vector of its own.
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"
template void std::vector<CActionInputControl, std::allocator<CActionInputControl> >::_M_insert_overflow(CActionInputControl *, CActionInputControl const &, std::__false_type const &, unsigned int, bool);
