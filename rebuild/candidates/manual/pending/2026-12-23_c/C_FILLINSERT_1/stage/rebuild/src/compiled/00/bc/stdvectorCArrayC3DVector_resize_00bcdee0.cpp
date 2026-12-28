// std::vector<CArray<C3DVector> >::resize(size_type n) -- STLport one-argument resize: resize(n, CArray<C3DVector>()) through the two-argument resize 0x00BCDE70
// Leaf: ?resize@?$vector@V?$CArray@VC3DVector@@@@V?$allocator@V?$CArray@VC3DVector@@@@@std@@@std@@QAEXI@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCDEE0, 36 bytes, thiscall, `ret 4`.
// Name: stands in all three PDBs; the landed 0x00BCDE70 lists this one-argument resize among its callers.
// Shape: the default value is three zero words in the frame. Its destructor is gone, because the compiler sees the bodies below resize(n, x) and that none of
//   them writes to the value. The helpers this file writes beside it are the functions 0x00BCD850..0x00BCDE70.
// Pick-any: ??0?$CArray@VC3DVector@@@@QAE@ABV0@@Z (home 0x006F0810, here 19 bytes), a copy that nothing calls; the landed 0x00B122C0 emits the same one.
// Pick-any: ??4?$CArray@VC3DVector@@@@QAEAAV0@ABV0@@Z (home 0x0075B8D0, here 19 bytes), a copy that nothing calls; the landed 0x00B122C0 emits the same one.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CArray.h"

namespace std {
template<> void FABLE_FASTCALL fill(CArray<C3DVector>* first, CArray<C3DVector>* last, const CArray<C3DVector>& x);   // 0x00BCD8F0
}
template void std::vector<CArray<C3DVector> >::resize(unsigned int);
