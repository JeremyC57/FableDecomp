// std::vector<C3DIndexedBoneWeight>::erase(iterator first, iterator last) -- move the tail down with the counted copy, set the finish, return first
// Leaf: ?erase@?$vector@VC3DIndexedBoneWeight@@V?$allocator@VC3DIndexedBoneWeight@@@std@@@std@@QAEPAVC3DIndexedBoneWeight@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A96AE0, 59 bytes, thiscall `ret 8`.
// Identity: its two callers are the resize(n, x) at 0x00A97DC0 and the resize(n) at 0x00A98280 (neither is a landed row). Both call
//   _M_fill_insert 0x00A97180 on the same vector, and that row is landed as the one of vector<C3DIndexedBoneWeight>, which fixes the element.
// Form: the STLport 4.6 text of stlport/fable_containers.h, explicitly instantiated, as the landed 0x00440E00.
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/C3DIndexedBoneWeight.h"
#include "stlport/fable_containers.h"

template C3DIndexedBoneWeight* std::vector<C3DIndexedBoneWeight >::erase(C3DIndexedBoneWeight*, C3DIndexedBoneWeight*);
