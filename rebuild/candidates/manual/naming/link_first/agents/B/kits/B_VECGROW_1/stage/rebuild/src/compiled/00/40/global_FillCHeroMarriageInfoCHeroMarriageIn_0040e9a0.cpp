// std::fill(first, last, x) on CActionInputControl -- STLport 4.6 _algobase.h: assign x to every element of [first, last)
// Leaf: ??$fill@PAVCActionInputControl@@V1@@std@@YIXPAVCActionInputControl@@0ABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040E9A0, 40 bytes, __fastcall `ret 4`.
// Identity (proven): called only by _M_fill_insert 0x00411DB0 of vector<CActionInputControl>, twice; 28-byte elements.
// Callees: none.
// Form: explicit instantiation of the template of stlport/fable_containers.h on the element of engine/CActionInputControl.h; it had an element class of its own.
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"
template void std::fill<CActionInputControl *, CActionInputControl>(CActionInputControl *, CActionInputControl *, CActionInputControl const &);
