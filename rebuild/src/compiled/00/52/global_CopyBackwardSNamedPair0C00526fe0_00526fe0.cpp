// std::__copy_backward(first, last, result, tag, distance) on CThingTypeInfo -- STLport 4.6 _algobase.h: copy [first, last) from the back so that it ends at result, return the start
// Leaf: ??$__copy_backward@PAVCThingTypeInfo@@PAV1@H@std@@YIPAVCThingTypeInfo@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00526FE0, 81 bytes, __fastcall `ret 0Ch`.
// Identity (proven): called only by _M_fill_insert 0x0052B9D0 of vector<CThingTypeInfo> and at 0x00527BFC in the stub beside it.
// Callees: CCharString::operator= 0x0099EFB0.
// Form: explicit instantiation of the template of stlport/fable_containers.h on the element of engine/CThingTypeInfo.h; it had an element class of its own.
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "stlport/fable_containers.h"
#include "engine/CThingTypeInfo.h"
template CThingTypeInfo * std::__copy_backward<CThingTypeInfo *, CThingTypeInfo *, int>(CThingTypeInfo *, CThingTypeInfo *, CThingTypeInfo *, std::random_access_iterator_tag const &, int *);
