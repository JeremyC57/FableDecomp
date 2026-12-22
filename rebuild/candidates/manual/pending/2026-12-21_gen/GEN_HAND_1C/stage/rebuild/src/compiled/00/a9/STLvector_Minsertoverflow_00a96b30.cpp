// std::vector<C3DVertex2>::_M_insert_overflow(position, x, const __false_type&, fill_len, atend) -- grow the vector and insert fill_len copies of x
// Leaf: ?_M_insert_overflow@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@IAEXPAVC3DVertex2@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A96B30, 233 bytes, thiscall `ret 14h`.
// Identity: the element is C3DVertex2 (32 bytes): the landed vector<C3DVertex2>::_M_fill_insert 0x00A97040 and C3DMeshFileVerticesChunk::AddVertex
//   0x00ABCEB0 (PDB name) call this vector's bodies with that type, and engine/C3DVertex2.h's memberwise copy gives the retail bytes.
// Callees: malloc, free, __uninitialized_copy 0x00A95A10 (x2), __uninitialized_fill_n 0x00A94950. Callers: 0x00A97040 and push_back 0x00ABED70.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?_M_insert_overflow@?$vector@USKeyRecord32@@V?$allocator@USKeyRecord32@@@std@@@std@@IAEXPAUSKeyRecord32@@ABU3@ABU__false_type@2@I_N@Z.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVertex2.h"
template void std::vector<C3DVertex2>::_M_insert_overflow(C3DVertex2*, const C3DVertex2&, const std::__false_type&, unsigned int, bool);
