// std::vector<C3DQuad2>::erase(iterator first, iterator last) -- move the tail down with the counted copy, set the finish, return first
// Leaf: ?erase@?$vector@VC3DQuad2@@V?$allocator@VC3DQuad2@@@std@@@std@@QAEPAVC3DQuad2@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE6430.
// Identity: the landed vector<C3DQuad2>::resize that calls it fixes the element type and binds erase.
// Shape: the STLport 4.6 text of stlport/fable_containers.h, explicitly instantiated, as the landed 0x00515C20. Was the shared stand-in
//   ?erase@CRetailVector_pod8@@ over a row-local vector.
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/C3DQuad2.h"
#include "stlport/fable_containers.h"

template C3DQuad2* std::vector<C3DQuad2 >::erase(C3DQuad2*, C3DQuad2*);
