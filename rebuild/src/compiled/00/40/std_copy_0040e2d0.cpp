// std::__copy<CActionInputControl*, CActionInputControl*, int>(first, last, result, const random_access_iterator_tag&, int*) -- counted
//   forward assignment of 28-byte elements, returns the advanced result
// Leaf: ??$__copy@PAVCActionInputControl@@PAV1@H@std@@YIPAVCActionInputControl@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040E2D0, 72 bytes, __fastcall (first ecx, last edx; result, tag, distance on the stack, `ret 0Ch`):
//   the signed count (reciprocal multiply for the division by 28), one element copied per iteration, the advanced result returned.
// Identity: STLport 4.6 _algobase.h `__copy(_RandomAccessIter, _RandomAccessIter, _OutputIter, const random_access_iterator_tag&,
//   _Distance*)` (stlport/fable_containers.h). reloc_bindings binds this spelling -> 0x0040E2D0 from the landed caller 0x004129F0
//   vector<CActionInputControl>::resize. The landed `Copy_SElement28_0040e2d0` over a 28-byte placeholder struct was a stand-in.
// Shape: explicit instantiation emits the header's inline template as its own COMDAT.
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"

template CActionInputControl* __fastcall std::__copy(CActionInputControl* first, CActionInputControl* last, CActionInputControl* result,
                                                     const std::random_access_iterator_tag&, int*);
