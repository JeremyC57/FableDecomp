// std::vector<C3DVertexBlend2>::insert(iterator, size_type, const T&) -- STLport 4.6 _vector.h: forwards to _M_fill_insert 0x00AC42F0
// Leaf: ?insert@?$vector@VC3DVertexBlend2@@V?$allocator@VC3DVertexBlend2@@@std@@@std@@QAEXPAVC3DVertexBlend2@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC4410; unreferenced in retail (no call, no data).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/C3DVertexBlend2.h"
template void std::vector<C3DVertexBlend2>::insert(
    iterator, size_type, const C3DVertexBlend2&);
