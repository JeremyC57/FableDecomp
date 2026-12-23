// std::__uninitialized_copy(first, last, result, tag) on CActionInputControl -- STLport 4.6 _uninitialized.h: copy-construct [first, last) into raw storage at result, return the end
// Leaf: ??$__uninitialized_copy@PAVCActionInputControl@@PAV1@@std@@YIPAVCActionInputControl@@PAV1@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040FF80, 74 bytes, __fastcall `ret 8`.
// Identity (proven): called only by _M_insert_overflow 0x004117C0 and _M_fill_insert 0x00411DB0 of vector<CActionInputControl>; 28-byte elements.
// Callees: none.
// Form: explicit instantiation of the template of stlport/fable_containers.h on the element of engine/CActionInputControl.h; it had an element class of its own.
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"
template CActionInputControl * std::__uninitialized_copy<CActionInputControl *, CActionInputControl *>(CActionInputControl *, CActionInputControl *, CActionInputControl *, std::__false_type const &);
