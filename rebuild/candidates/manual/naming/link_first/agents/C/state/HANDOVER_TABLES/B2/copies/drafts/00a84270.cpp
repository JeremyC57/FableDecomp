// std::vector<std::list<C2DLineF>>::_M_insert_overflow(pointer position, const value_type& x, const __false_type&, size_type fill_len, bool atend) -- STLport growth insert of the per-node line lists: allocate size + max(size, fill_len), copy-construct the head, x once (inline list copy) or fill_len times, the tail unless atend, destroy and free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V?$allocator@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@2@@std@@IAEXPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@2@ABV32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A84270, 258 bytes, thiscall `ret 14h` (five arguments).
// Identity (proven): its only caller is this vector's _M_fill_insert 0x00A84690 (the overflow branch, `push 0` atend); the
//   element is list<C2DLineF> (4 bytes, 0x18-byte nodes) -- CNavQuadTree::CNavigationLayer::LineLists, whose operator=
//   0x00A83D70 calls the same landed helpers.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14; __uninitialized_copy 0x00A831D0 (head and tail), __uninitialized_fill_n
//   0x00A826D0, __destroy_aux 0x00A827D0 (the inline _M_clear), list<C2DLineF>::_M_insert_dispatch 0x005152C0 (inside
//   the inline list copy constructor of the single x).
// Shape: STLport 4.6 vector.c verbatim (no EH), the 0x00A75010 model with _M_clear inline; the list copy ctor inline
//   (null node proxy, malloc'd self-linked sentinel, insert(begin(), x.begin(), x.end()) with the non-const iterator
//   built in its argument slot by its user copy constructor).
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
typedef std::list<C2DLineF> Lines;
template void std::vector<Lines>::_M_insert_overflow(Lines*, const Lines&, const std::__false_type&, unsigned int, bool);
