// std::vector<C3DVertex2>::push_back(const C3DVertex2& x) -- construct at the end, or grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@QAEXABVC3DVertex2@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABED70, 94 bytes, thiscall `ret 4`.
// Identity: C3DMeshFileVerticesChunk::AddVertex 0x00ABCEB0 (PDB name, a const C3DVertex2& argument) calls it with this spelling.
// Callees: vector<C3DVertex2>::_M_insert_overflow 0x00A96B30 (declared only here).
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?PushBack_SRecord32_00abed70@CRetailVector_SRecord32@@QAEXABUSRecord32@@@Z.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVertex2.h"
template void std::vector<C3DVertex2>::push_back(const C3DVertex2&);
