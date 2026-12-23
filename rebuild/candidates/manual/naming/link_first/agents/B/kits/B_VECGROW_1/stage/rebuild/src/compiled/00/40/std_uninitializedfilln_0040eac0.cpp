// std::__uninitialized_fill_n(first, n, x, tag) on CActionInputControl -- STLport 4.6 _uninitialized.h: copy-construct n copies of x into raw storage at first, return the end
// Leaf: ??$__uninitialized_fill_n@PAVCActionInputControl@@IV1@@std@@YIPAVCActionInputControl@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040EAC0, 70 bytes, __fastcall `ret 8`.
// Identity (proven): called only by _M_insert_overflow 0x004117C0 and _M_fill_insert 0x00411DB0 of vector<CActionInputControl>, and at 0x0040FFFA in the stub beside them; 28-byte elements.
// Callees: none.
// Form: explicit instantiation of the template of stlport/fable_containers.h on the element of engine/CActionInputControl.h; it had an element class of its own.
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"
template CActionInputControl * std::__uninitialized_fill_n<CActionInputControl *, unsigned int, CActionInputControl>(CActionInputControl *, unsigned int, CActionInputControl const &, std::__false_type const &);
