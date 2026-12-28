// std::vector<CArray<C2DLineF>>::resize(size_type new_size) -- STLport one-argument resize: resize(new_size, CArray<C2DLineF>()) through the out-of-line two-argument resize; the zero default value needs no destruction
// Leaf: ?resize@?$vector@V?$CArray@VC2DLineF@@@@V?$allocator@V?$CArray@VC2DLineF@@@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A752A0, 36 bytes, thiscall, `ret 4`.
// Identity (proven): FableWin.pdb ?resize@?$vector@V?$CArray@VC2DLineF@@@@...@QAEXI@Z; the landed vector<CArray<C2DLineF> >::resize(n, x) 0x00A75230 lists this one-argument resize among its callers.
// Callees: vector<CArray<C2DLineF>>::resize(size_type, const value_type&) 0x00A75230 (thiscall, `ret 8`).
// Shape (family K030, representative 0x0086DE40): STLport 4.6 `void resize(size_type __new_size) { resize(__new_size,
//   _Tp()); }` -- the default value is three zero words in the frame (a value-initialised pair / an empty CArray), whose
//   inline destructor folds to nothing because its storage pointers are known null -- VC7.1 knows that only because the two-argument resize has a same-TU body that never writes through the value reference (the retail TU holds the real one; declaration-only, the temporary's destroy loop and free stay).
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "engine/C2DLineF.h"
#include "engine/CArray.h"
template void std::vector<CArray<C2DLineF> >::resize(unsigned int);
