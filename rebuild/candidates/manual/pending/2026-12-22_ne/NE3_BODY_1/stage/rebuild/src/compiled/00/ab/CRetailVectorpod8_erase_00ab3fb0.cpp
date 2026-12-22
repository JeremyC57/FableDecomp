// std::vector<_D3DVERTEXELEMENT9>::erase(iterator first, iterator last) -- move the tail down with the counted copy, set the finish, return first
// Leaf: ?erase@?$vector@U_D3DVERTEXELEMENT9@@V?$allocator@U_D3DVERTEXELEMENT9@@@std@@@std@@QAEPAU_D3DVERTEXELEMENT9@@PAU3@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB3FB0.
// Identity: the landed vector<_D3DVERTEXELEMENT9>::resize that calls it fixes the element type and binds erase.
// Shape: the STLport 4.6 text of stlport/fable_containers.h, explicitly instantiated, as the landed 0x00515C20. Was the shared stand-in
//   ?erase@CRetailVector_pod8@@ over a row-local vector.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#include "engine/Direct3D9Types.h"
#include "stlport/fable_containers.h"

template _D3DVERTEXELEMENT9* std::vector<_D3DVERTEXELEMENT9 >::erase(_D3DVERTEXELEMENT9*, _D3DVERTEXELEMENT9*);
