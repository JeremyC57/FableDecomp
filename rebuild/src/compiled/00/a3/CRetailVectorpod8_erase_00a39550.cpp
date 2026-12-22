// std::vector<std::pair<unsigned long, long>>::erase(iterator first, iterator last) -- move the tail down with the counted copy, set the finish, return first
// Leaf: ?erase@?$vector@U?$pair@KJ@std@@V?$allocator@U?$pair@KJ@std@@@2@@std@@QAEPAU?$pair@KJ@2@PAU32@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A39550.
// Identity: the landed vector<pair<unsigned long,long>>::resize that calls it fixes the element type and binds erase.
// Shape: the STLport 4.6 text of stlport/fable_containers.h, explicitly instantiated, as the landed 0x00515C20. Was the shared stand-in
//   ?erase@CRetailVector_pod8@@ over a row-local vector.
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"

template std::pair<unsigned long, long>* std::vector<std::pair<unsigned long, long> >::erase(std::pair<unsigned long, long>*, std::pair<unsigned long, long>*);
