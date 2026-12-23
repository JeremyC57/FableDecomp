// std::vector<CHeightMapCell>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@VCHeightMapCell@@V?$allocator@VCHeightMapCell@@@std@@@std@@IAEXPAVCHeightMapCell@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F6BB0, thiscall `ret 14h`.
// Identity (proven): called by _M_fill_insert 0x008F6C90 of the same vector; 12-byte cells.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x008F6800, __uninitialized_fill_n 0x008F6860.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CHeightMapCell.h; it had a vector of its own.
#include "stlport/fable_containers.h"
#include "engine/CHeightMapCell.h"
template void std::vector<CHeightMapCell, std::allocator<CHeightMapCell> >::_M_insert_overflow(CHeightMapCell *, CHeightMapCell const &, std::__false_type const &, unsigned int, bool);
