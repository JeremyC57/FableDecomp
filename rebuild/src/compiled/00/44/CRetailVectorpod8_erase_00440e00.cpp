// std::vector<C2DVector>::erase(iterator first, iterator last) -- move the tail down with the counted copy, set the finish, return first
// Leaf: ?erase@?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEPAVC2DVector@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00440E00, 59 bytes, thiscall `ret 8`.
// Identity: called by std::vector<C2DVector>::resize(n) 0x00AE7B10 (and resize(n, x) 0x00475E92), which fixes the element.
// Form: the STLport 4.6 text of stlport/fable_containers.h, explicitly instantiated, as the landed 0x00515C20.
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"

template C2DVector* std::vector<C2DVector >::erase(C2DVector*, C2DVector*);
