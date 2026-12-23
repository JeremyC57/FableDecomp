// std::__uninitialized_copy(first, last, result, tag) on CThingTypeInfo -- STLport 4.6 _uninitialized.h: copy-construct [first, last) into raw storage at result, return the end
// Leaf: ??$__uninitialized_copy@PAVCThingTypeInfo@@PAV1@@std@@YIPAVCThingTypeInfo@@PAV1@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00527BB0, 60 bytes, __fastcall `ret 8`.
// Identity (proven): called only by _M_insert_overflow 0x0052B3D0 and _M_fill_insert 0x0052B9D0 of vector<CThingTypeInfo>.
// Callees: CCharString copy constructor 0x0099EC30.
// Form: explicit instantiation of the template of stlport/fable_containers.h on the element of engine/CThingTypeInfo.h; it had an element class of its own.
#include "stlport/fable_containers.h"
#include "engine/CThingTypeInfo.h"
template CThingTypeInfo * std::__uninitialized_copy<CThingTypeInfo *, CThingTypeInfo *>(CThingTypeInfo *, CThingTypeInfo *, CThingTypeInfo *, std::__false_type const &);
