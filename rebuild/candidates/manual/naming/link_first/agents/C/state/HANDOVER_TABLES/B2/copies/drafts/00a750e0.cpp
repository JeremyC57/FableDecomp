// std::vector<CArray<C2DLineF>>::_M_fill_insert(iterator pos, size_type n, const value_type& x) -- STLport fill insert of n copies of one line array: in place through a local copy of x when the spare capacity holds n (shift the tail, then fill), else hand over to _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@V?$CArray@VC2DLineF@@@@V?$allocator@V?$CArray@VC2DLineF@@@@@std@@@std@@QAEXPAV?$CArray@VC2DLineF@@@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A750E0, 308 bytes, thiscall `ret 0Ch`.
// Identity (proven): the landed vector<CArray<C2DLineF>>::resize 0x00A75230 (CPhysicsMesh::NavigationLines) calls it and
//   binds exactly this symbol; its overflow path is the landed _M_insert_overflow 0x00A75010 of the same vector.
// Callees: vector<C2DLineF>'s copy ctor 0x00514EB0 (the local x copy), __uninitialized_copy 0x00A74CA0 and
//   __uninitialized_fill_n 0x00A74A20 (landed, __fastcall), __copy_backward 0x00A74D90 and fill 0x00A74E20 (landed,
//   __fastcall, out-of-line element operator=), _M_insert_overflow 0x00A75010, free 0x00BFEA14 (the copy's destructor).
// Shape: STLport 4.6 vector.c `_M_fill_insert` verbatim (no EH); the tag-taking copy helpers are the bodies of the shared header, in sight
//   and out of line; they never read their tags, so VC homes the tags on argument slots as retail does.
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "engine/C2DLineF.h"
#include "engine/CArray.h"
template void std::vector<CArray<C2DLineF> >::_M_fill_insert(CArray<C2DLineF>*, unsigned int, const CArray<C2DLineF>&);
