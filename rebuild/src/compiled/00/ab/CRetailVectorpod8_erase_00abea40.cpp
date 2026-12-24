// std::vector<C3DVertexBlend2>::erase(C3DVertexBlend2* first, C3DVertexBlend2* last) -- STLport 4.6 range erase: move the tail down, set the finish, return first
// Leaf: ?erase@?$vector@VC3DVertexBlend2@@V?$allocator@VC3DVertexBlend2@@@std@@@std@@QAEPAVC3DVertexBlend2@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABEA40, 59 bytes, thiscall, `ret 8`. Caller: C3DGroup2::Resize 0x00AC41D0.
// Shape: the SGI counted __copy inlined (the source pointer folded into an offset from the destination); the element's destructor is trivial.
#include "engine/C3DVertexBlend2.h"
#include "stlport/fable_containers.h"
template C3DVertexBlend2* std::vector<C3DVertexBlend2>::erase(C3DVertexBlend2*, C3DVertexBlend2*);
