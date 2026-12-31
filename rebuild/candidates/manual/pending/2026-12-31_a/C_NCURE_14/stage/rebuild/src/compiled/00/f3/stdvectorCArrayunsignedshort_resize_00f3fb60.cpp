// std::vector<CArray<unsigned short> >::resize(size_type new_size) -- STLport one-argument resize: resize(new_size, CArray<unsigned short>()) through the out-of-line two-argument resize; the empty default array needs no destruction
// Inline-budget: FABLE_STLP_OUTOFLINE_UNINIT_COPY, FABLE_STLP_OUTOFLINE_UNINIT_FILL_N, FABLE_RETAIL_STLP_FILL_NOINLINE, FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE (noinline) -- _M_fill_insert 0x00F3F960 and _M_insert_overflow 0x00F3F890 call these helpers (0x00F3B760, 0x00F3B7D0, 0x00F3B850, 0x00F3B8F0) in Fable.exe; without one of them the copy of 0x00F3F960 has 309, 312 or 318 bytes for 308.
// Leaf: ?resize@?$vector@V?$CArray@G@@V?$allocator@V?$CArray@G@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F3FB60, 36 bytes, thiscall, `ret 4`.
// Identity: byte twin of the landed 0x00A4B1D0 vector<CLipSyncFrameData>::resize(size_type); the only relocation is the two-argument
//   resize 0x00F3FAF0, catalogued std::vector<CArray<unsigned short>>::resize (its 12-byte element stride: `imul 0x2AAAAAAB ; sar 1`, its
//   erase 0x00F3F7C0 / _M_fill_insert 0x00F3F960 of the same vector, in the CTriangleStripifier2 TU), whose only caller is this row
//   (0x00F3FB79). Both PDB name sets hold ?resize@?$vector@V?$CArray@G@@V?$allocator@V?$CArray@G@@@std@@@std@@QAEXI@Z. No caller of
//   0x00F3FB60 itself (unreferenced COMDAT). The catalog label `_Umove<EWeaponClass*>` is wrong.
// Callees: vector<CArray<unsigned short> >::resize(size_type, const value_type&) 0x00F3FAF0 (thiscall, `ret 8`).
// Shape: the twin's (STLport 4.6 `void resize(size_type __new_size) { resize(__new_size, _Tp()); }`): the default value is three zero
//   words in the frame, whose inline destructor folds away because the whole chain resize(n, x) -> _M_fill_insert ->
//   _M_insert_overflow is in view (FABLE_RETAIL_STLP_VECTOR) and never writes through the value reference.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CArray.h"
typedef CArray<unsigned short> TElem;
template void std::vector<TElem>::resize(unsigned int);
