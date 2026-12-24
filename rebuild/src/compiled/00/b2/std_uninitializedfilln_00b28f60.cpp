// std::__uninitialized_fill_n<CCamera*, unsigned int, CCamera>(first, n, x, __false_type) -- copy-construct n cameras from x
// Leaf: ??$__uninitialized_fill_n@PAVCCamera@@IV1@@std@@YIPAVCCamera@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B28F60, 122 bytes, /Gr TU, speed mode, `ret 8`.
// Identity: called by std::vector<CCamera>::_M_insert_overflow 0x00B29840, which names this instance.
// Body: the STLport 4.6 template of the shared stlport/fable_containers.h, explicitly instantiated (form of landed 0x00B82D00).
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CCamera.h"
#include "stlport/fable_containers.h"
template CCamera* std::__uninitialized_fill_n<CCamera*,unsigned int,CCamera>(CCamera*, unsigned int, const CCamera&, const std::__false_type&);
