// std::vector<short>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@FV?$allocator@F@std@@@std@@IAEXPAFABFABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00710980, 209 bytes, thiscall `ret 14h`.
// Identity (proven): 2-byte elements; CAnimSet::AddAnim 0x0070D2F0 appends to CAnimSet::Anims, a vector<short>, with it.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, memmove 0x00BFEAE6.
// Form: explicit instantiation of the member of stlport/fable_containers.h; it had a vector of its own.
#include "stlport/fable_containers.h"
template void std::vector<short, std::allocator<short> >::_M_insert_overflow(short *, short const &, std::__true_type const &, unsigned int, bool);
