// std::__uninitialized_copy(const CLineVector* first, const CLineVector* last, CLineVector* result, const __false_type&) -- copy-construct a range of C2DLineF vectors into raw storage (each copy allocates its own block and copies the 16-byte lines), return the end
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A74CA0, 148 bytes, `ret 8` (/Gr: first in ecx, last in edx; result and the tag
//   reference on the stack).
// Callers: 0x00A75069, 0x00A750B6, 0x00A7515D, 0x00A751B7 (the vector<vector<C2DLineF> > insert/grow paths). Callee:
//   malloc 0x00BFEA0E.
// Label: catalog "MultiArray_CopyElements" is descriptive.
// Shape: STLport `for (; first != last; ++first, ++cur) _Construct(&*cur, *first); return cur;` with the placement-new
//   null test and vector's copy constructor inline (as 0x00A74A20): `_Vector_base(x.size(), x.get_allocator())` then
//   `_M_finish = __uninitialized_copy(x._M_start, x._M_finish, _M_start, __false_type())`, the inner copy inline too.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a74ca0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__uninitialized_copy@PAV?$CArray@VC2DLineF@@@@PAV1@@std@@YIPAV?$CArray@VC2DLineF@@@@PAV1@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_OUTOFLINE
#include "engine/C2DLineF.h"
#include "engine/CArray.h"

typedef CArray<C2DLineF> Lines;
template Lines* std::__uninitialized_copy(Lines*, Lines*, Lines*, const std::__false_type&);
