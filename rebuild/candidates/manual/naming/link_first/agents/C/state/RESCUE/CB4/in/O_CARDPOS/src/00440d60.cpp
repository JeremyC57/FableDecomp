// std::vector<C2DVector, std::allocator<C2DVector> >::~vector() -- STLport vector destructor: free the block when there is one (the plain elements need no
//   destruction, and the destructor of the base is expanded)
// Leaf: ??1?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00440D60, 14 bytes, thiscall (unit built for size).
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
template std::vector<C2DVector, std::allocator<C2DVector> >::~vector();
