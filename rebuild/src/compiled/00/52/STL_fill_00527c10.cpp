// std::fill(first, last, x) on CThingTypeInfo -- STLport 4.6 _algobase.h: assign x to every element of [first, last)
// Leaf: ??$fill@PAVCThingTypeInfo@@V1@@std@@YIXPAVCThingTypeInfo@@0ABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00527C10, 52 bytes, __fastcall `ret 4`.
// Identity (proven): its one caller is _M_fill_insert 0x0052B9D0 of vector<CThingTypeInfo>.
// Callees: CCharString::operator= 0x0099EFB0.
// Form: explicit instantiation of the template of stlport/fable_containers.h on the element of engine/CThingTypeInfo.h; it had an element class of its own.
#include "stlport/fable_containers.h"
#include "engine/CThingTypeInfo.h"
template void std::fill<CThingTypeInfo *, CThingTypeInfo>(CThingTypeInfo *, CThingTypeInfo *, CThingTypeInfo const &);
