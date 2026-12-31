// std::vector<CArray<long>>::resize(size_type new_size) -- STLport one-argument resize: resize(new_size, CArray<long>()) through the out-of-line two-argument resize; the zero default value needs no destruction
// Inline-budget: FABLE_STLP_OUTOFLINE_UNINIT_COPY, FABLE_STLP_OUTOFLINE_UNINIT_FILL_N, FABLE_RETAIL_STLP_FILL_NOINLINE, FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE (noinline) -- _M_fill_insert 0x00AFE7C0 and _M_insert_overflow 0x00AFE6F0 call these helpers (0x00AFE5C0, 0x00AFE4B0, fill, __copy_backward) in Fable.exe; without one of them the copy of 0x00AFE7C0 has 312, 309, 309 or 318 bytes (in this order) for 308.
// Leaf: ?resize@?$vector@V?$CArray@J@@V?$allocator@V?$CArray@J@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AFE980, 36 bytes, thiscall, `ret 4`.
// Identity (proven): FableWin.pdb ?resize@?$vector@V?$CArray@J@@...@QAEXI@Z; callee the landed vector<CArray<long> >::resize(n, x) 0x00AFE910.
// Callees: vector<CArray<long>>::resize(size_type, const value_type&) 0x00AFE910 (thiscall, `ret 8`).
// Shape (family K030, representative 0x0086DE40): STLport 4.6 `void resize(size_type __new_size) { resize(__new_size,
//   _Tp()); }` -- the default value is three zero words in the frame (a value-initialised pair / an empty CArray), whose
//   inline destructor folds to nothing because its storage pointers are known null -- VC7.1 knows that only because the two-argument resize has a same-TU body that never writes through the value reference (the whole chain resize(n, x) -> _M_fill_insert -> _M_insert_overflow is in view, FABLE_RETAIL_STLP_VECTOR; with _M_fill_insert declared only, the temporary's free stays: 63 bytes).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CArray.h"
typedef CArray<long> TElem;
template void std::vector<TElem>::resize(unsigned int);
