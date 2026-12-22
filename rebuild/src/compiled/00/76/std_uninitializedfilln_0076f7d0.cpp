// std::__uninitialized_fill_n for std::pair<C3DVector, C3DVector> -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@VC3DVector@@V1@@std@@IU12@@std@@YIPAU?$pair@VC3DVector@@V1@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076F7D0, length 68 bytes (`ret 8`).
// Identity: the catalog label "GFExplicitNew<N3DPrimitive::CAnimatedBlock>" is propagated across byte-identical bodies; this
//   is STLport's `__uninitialized_fill_n(first, n, x, __false_type)` (the fill path of vector::_M_fill_insert / resize /
//   _M_insert_overflow), returning first + n (`ret 8`: x and the empty tag on the stack, first/n in ecx/edx).
// Caller: the vector insert/realloc at 0x007700D0.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
template std::pair<C3DVector, C3DVector>* __fastcall std::__uninitialized_fill_n(std::pair<C3DVector, C3DVector>*, unsigned int, const std::pair<C3DVector, C3DVector>&, const std::__false_type&);
