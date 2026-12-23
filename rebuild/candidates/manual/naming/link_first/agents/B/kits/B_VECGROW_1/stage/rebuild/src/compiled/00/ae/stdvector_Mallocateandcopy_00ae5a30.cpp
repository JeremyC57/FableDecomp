// std::vector<C3DVertexBlend2>::_M_allocate_and_copy(n, first, last) -- STLport 4.6 _vector.h: allocate n elements (none for zero), copy-construct [first, last) into them, return the block
// Leaf: ??$_M_allocate_and_copy@PBVC3DVertexBlend2@@@?$vector@VC3DVertexBlend2@@V?$allocator@VC3DVertexBlend2@@@std@@@std@@IAEPAVC3DVertexBlend2@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE5A30, thiscall `ret 0Ch`.
// Identity (proven): its one caller is operator= 0x00AE6690 of vector<C3DVertexBlend2>, the vertex blends of C3DGroup2 (Ego_r.pdb).
// Callees: malloc 0x00BFEA0E.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/C3DVertexBlend2.h; it had a vector of its own.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "stlport/fable_containers.h"
#include "engine/C3DVertexBlend2.h"
template C3DVertexBlend2 * std::vector<C3DVertexBlend2, std::allocator<C3DVertexBlend2> >::_M_allocate_and_copy<C3DVertexBlend2 const *>(unsigned int, C3DVertexBlend2 const *, C3DVertexBlend2 const *);
