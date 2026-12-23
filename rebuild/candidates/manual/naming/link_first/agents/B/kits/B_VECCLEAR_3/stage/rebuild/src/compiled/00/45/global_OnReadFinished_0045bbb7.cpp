// std::vector<CRGBColour>::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045BBB7, 14 bytes, thiscall; size TU
// Identity: its only caller is operator= 0x0045BAAA of this vector; def copies call it for their colour vectors (0x0046CE2D five times, 0x0045A159, 0x0082CAC0, 0x0082CD00).
// Callees: free 0x00BFEA14.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CRGBColour.h"
#pragma optimize("s", on)
template void std::vector<CRGBColour>::_M_clear();
