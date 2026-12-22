// std::__uninitialized_fill_n(first, n, x, const __false_type&) over C3DVertex2 -- copy-construct x into n raw slots
// Leaf: ??$__uninitialized_fill_n@PAVC3DVertex2@@IV1@@std@@YIPAVC3DVertex2@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A94950, 80 bytes, `ret 8`, /Gr __fastcall.
// Identity: the element is C3DVertex2 (32 bytes): the landed vector<C3DVertex2>::_M_fill_insert 0x00A97040 and C3DMeshFileVerticesChunk::AddVertex
//   0x00ABCEB0 (PDB name) call this vector's bodies with that type, and engine/C3DVertex2.h's memberwise copy gives the retail bytes.
// Callees: none. Callers: vector<C3DVertex2>::_M_insert_overflow 0x00A96B30 and _M_fill_insert 0x00A97040.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ??$__uninitialized_fill_n@PAUSKeyRecord32@@IU1@@std@@YIPAUSKeyRecord32@@PAU1@IABU1@ABU__false_type@0@@Z.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVertex2.h"
template C3DVertex2* __fastcall std::__uninitialized_fill_n<C3DVertex2*, unsigned int, C3DVertex2>(C3DVertex2*, unsigned int, const C3DVertex2&, const std::__false_type&);
