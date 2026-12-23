// std::__uninitialized_fill_n(first, n, x, tag) on CThingTypeInfo -- STLport 4.6 _uninitialized.h: copy-construct n copies of x into raw storage at first, return the end
// Leaf: ??$__uninitialized_fill_n@PAVCThingTypeInfo@@IV1@@std@@YIPAVCThingTypeInfo@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00526E40, 56 bytes, __fastcall `ret 8`.
// Identity (proven): called only by _M_insert_overflow 0x0052B3D0 and _M_fill_insert 0x0052B9D0 of vector<CThingTypeInfo>, and at 0x00527C5A in the stub beside them.
// Callees: CCharString copy constructor 0x0099EC30.
// Form: explicit instantiation of the template of stlport/fable_containers.h on the element of engine/CThingTypeInfo.h; it had an element class of its own.
#include "stlport/fable_containers.h"
#include "engine/CThingTypeInfo.h"
template CThingTypeInfo * std::__uninitialized_fill_n<CThingTypeInfo *, unsigned int, CThingTypeInfo>(CThingTypeInfo *, unsigned int, CThingTypeInfo const &, std::__false_type const &);
