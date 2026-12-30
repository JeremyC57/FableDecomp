// std::vector<int>::clear() -- erase(begin(), end()): the copy-down of the (empty) tail and the new end pointer
// Leaf: ?clear@?$vector@HV?$allocator@H@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00567AC0, length 41 bytes (+ int3 padding).
// Form: as row 0x00616C30 (the same template function), shared headers.
#include "stlport/fable_containers.h"
template void std::vector<int, std::allocator<int> >::clear();
