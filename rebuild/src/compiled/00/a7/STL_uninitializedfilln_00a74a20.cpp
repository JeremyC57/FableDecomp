// std::__uninitialized_fill_n(CLineVector* first, unsigned int n, const CLineVector& x, const __false_type&) -- copy-construct n copies of one C2DLineF vector into raw storage (each copy allocates its own block and copies the 16-byte lines), return the end
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A74A20, 159 bytes (+ int3 padding to 160), `ret 8` (/Gr: first in ecx, n in edx;
//   x and the tag reference on the stack).
// Callers: 0x00A74D4A, 0x00A7509A, 0x00A75196 (the vector<vector<C2DLineF> > fill/insert paths). Callee: malloc 0x00BFEA0E.
// Label: catalog "Vector_ConstructRanges_16ByteElements" is descriptive.
// Shape: STLport `for (; n > 0; --n, ++cur) _Construct(&*cur, x); return cur;` with an unsigned count (`jbe`), the
//   placement-new null test, and vector's copy constructor inline: `_Vector_base(x.size(), x.get_allocator())` (three
//   zero stores, `n ? malloc(n * 16) : 0`, start/finish/end stores) then `_M_finish = __uninitialized_copy(x._M_start,
//   x._M_finish, _M_start, __false_type())` -- the inner copy is inline too (null-tested placement copy of four dwords).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a74a20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__uninitialized_fill_n@PAV?$CArray@VC2DLineF@@@@IV1@@std@@YIPAV?$CArray@VC2DLineF@@@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_OUTOFLINE
#include "engine/C2DLineF.h"
#include "engine/CArray.h"

typedef CArray<C2DLineF> Lines;
template Lines* std::__uninitialized_fill_n(Lines*, unsigned int, const Lines&, const std::__false_type&);
