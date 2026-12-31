// std::_Deque_base<CBezierCurve>::_M_destroy_nodes -- gives the blocks of the nodes back
// Leaf: ?_M_destroy_nodes@?$_Deque_base@VCBezierCurve@@V?$allocator@VCBezierCurve@@@std@@@std@@IAEXPAPAVCBezierCurve@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00913690.
#define FABLE_RETAIL_C2DVECTOR
#include "engine/CBezierCurve.h"
#include "stlport/fable_deque.h"
template void std::_Deque_base<CBezierCurve, std::allocator<CBezierCurve> >::_M_destroy_nodes(CBezierCurve**, CBezierCurve**);
