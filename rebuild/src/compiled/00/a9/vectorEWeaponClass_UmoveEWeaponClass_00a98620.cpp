// std::vector<CCountedPointer<C3DGroup2> >::resize(size_type) -- STLport 4.6 _vector.h: resize(n, T())
// Leaf: ?resize@?$vector@V?$CCountedPointer@VC3DGroup2@@@@V?$allocator@V?$CCountedPointer@VC3DGroup2@@@@@std@@@std@@QAEXI@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A98620, 32 bytes, thiscall, `ret 4`.
// Callee: resize(size_type, const T&) of the same vector 0x00A985A0, which fixes the element.
// Unit and shape: as the landed twin 0x00A98600 (vector<CCountedPointer<C3DClothPrimitive> >).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD             // STLport's own dispatch, in _M_fill_insert
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class C3DGroup2;
template void std::vector<CCountedPointer<C3DGroup2> >::resize(unsigned int);
