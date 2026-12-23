// std::vector<CEngineMap *>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@PAVCEngineMap@@V?$allocator@PAVCEngineMap@@@std@@@std@@IAEXPAPAVCEngineMap@@ABQAV3@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B43E10, 216 bytes, thiscall `ret 14h`.
// Identity (proven): its one caller is _M_fill_insert 0x00B43F80 of vector<CEngineMap*>, the type of CEngineWorldMap::MapList (Ego_r.pdb).
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, memmove 0x00BFEAE6.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CEngineMap.h; it had a vector of its own.
#include "stlport/fable_containers.h"
#include "engine/CEngineMap.h"
template void std::vector<CEngineMap *, std::allocator<CEngineMap *> >::_M_insert_overflow(CEngineMap **, CEngineMap *const &, std::__true_type const &, unsigned int, bool);
