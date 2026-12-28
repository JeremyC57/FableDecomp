// std::vector<std::list<C2DLineF>>::_M_fill_insert(iterator pos, size_type n, const value_type& x) -- STLport fill insert of n copies of one line list: in place through a local copy of x when the spare capacity holds n (shift the tail, then fill), else hand over to _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V?$allocator@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@2@@std@@QAEXPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@2@IABV32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A84690, 260 bytes, thiscall `ret 0Ch`.
// Identity (proven): called by the landed vector<list<C2DLineF> >::resize 0x00A85240 (CNavigationLayer::LineLists); its
//   overflow branch is this vector's _M_insert_overflow 0x00A84270. The landed resize binds it with an invented
//   `vector_allocator` second argument; the allocator here is std::allocator, as the landed operator= 0x00A83D70 of the
//   same vector (via CNavigationLayer::operator=) spells it.
// Callees: list<C2DLineF> copy ctor 0x00518D80 and the list base dtor _List_base<C2DLineF>::~_List_base 0x005127A0 (the local x copy,
//   out of line), __uninitialized_copy
//   0x00A831D0, __copy_backward_ptrs 0x00A83230, __uninitialized_fill_n 0x00A826D0, fill 0x00A82620 (all __fastcall),
//   _M_insert_overflow 0x00A84270.
// Shape: STLport 4.6 vector.c `_M_fill_insert` verbatim (no EH); the tag-taking helpers are the bodies of the shared header, in sight and
//   out of line; they never read their tags, so the tags are homed on argument slots as in retail.
// NF246 (2026-11-22, the 0x005127A0 family, nf243 NOTES section 2): in-place respelling of the row-local list model: the declared
//   destructor moves from `list` to `_List_base` (list's implicit inline destructor calls it), so the x copy's destructor call binds
//   ??1?$_List_base@VC2DLineF@@..@std@@QAE@XZ at 0x005127A0, as retail. No class token added; nothing new defined.
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
typedef std::list<C2DLineF> Lines;
template void std::vector<Lines>::_M_fill_insert(Lines*, unsigned int, const Lines&);
