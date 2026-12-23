// std::vector<CVertexBufferWin32 *>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@PAVCVertexBufferWin32@@V?$allocator@PAVCVertexBufferWin32@@@std@@@std@@IAEXPAPAVCVertexBufferWin32@@ABQAV3@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E3330, 216 bytes, thiscall `ret 14h`.
// Identity (proven): its one caller is _M_fill_insert 0x009E3430 of vector<CVertexBufferWin32*>, the type of CFontManager::VertexBuffers (Ego_r.pdb).
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, memmove 0x00BFEAE6.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CVertexBufferWin32.h; it had a vector of its own.
#include "stlport/fable_containers.h"
#include "engine/CVertexBufferWin32.h"
template void std::vector<CVertexBufferWin32 *, std::allocator<CVertexBufferWin32 *> >::_M_insert_overflow(CVertexBufferWin32 **, CVertexBufferWin32 *const &, std::__true_type const &, unsigned int, bool);
