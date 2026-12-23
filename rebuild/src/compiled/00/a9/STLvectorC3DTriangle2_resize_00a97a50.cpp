// std::vector<C3DTriangle2>::resize(unsigned int new_size, const C3DTriangle2& x) -- STLport resize of a 6-byte index-triangle vector: erase the tail past new_size, or fill-insert copies of x at the end
// Leaf: ?resize@?$vector@VC3DTriangle2@@V?$allocator@VC3DTriangle2@@@std@@@std@@QAEXIABVC3DTriangle2@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A97A50, 85 bytes (+ int3 padding), `__fastcall` (this -> esi, start -> edi), `ret 8`.
// Identity: the landed C3DMeshFileTrianglesChunk::ReadFromFile 0x00ABD280 calls it (0x00ABD2F5) as TriangleList.resize(n,
//   T()) and names it vector<C3DTriangle2>::resize; its _M_fill_insert 0x00A96F00 uses the C3DTriangle2 uninitialized copy
//   0x00A6E350. Element is Ego_r.pdb C3DTriangle2 (unsigned short VertexIndex[3]; 6 bytes). Other callers: 0x00A9096D,
//   0x00A9815D, 0x00A98330, 0x00AE3D6B. The catalog's "vector<CBrainBehaviour>::resize" is propagated.
// Callees: STLport __copy<C3DTriangle2*, C3DTriangle2*, int>(first, last, result, const random_access_iterator_tag&,
//   int*) 0x00A744B0 (`__fastcall`: first ecx, last edx; the empty tag by reference into the dead new_size slot),
//   vector::_M_fill_insert(pos, n, x) 0x00A96F00 (catalog "Vector_Assign_C3DTriangle2_Vertices").
// Shape: STLport 4.6 `if (__new_size < size()) erase(begin() + __new_size, end()); else insert(end(), __new_size -
//   size(), __x);` -- erase is `__i = __copy_ptrs(__last, _M_finish, __first, __false_type()); _Destroy(__i, _M_finish);
//   _M_finish = __i;` (the destroy loop of the trivially destructible record compiles away); size() is the 0x2AAAAAAB
//   reciprocal divide by 6. Byte twin of 0x00A55670 (vector<C3DAnimationSequenceData::C3DVectorWord>, other callees).
// Form: explicit instantiation of the shared header's body.
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DTRIANGLE2
#include "fable_string.h"
#include "engine/C3DTriangle2.h"
#include "stlport/fable_containers.h"
template void std::vector<C3DTriangle2>::resize(unsigned int, const C3DTriangle2&);
