// std::__uninitialized_fill_n for CInputEventPackage -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAVCInputEventPackage@@IV1@@std@@YIPAVCInputEventPackage@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F6C90, length 106 bytes (`ret 8`).
// Identity: the catalog label "GFExplicitNew<N3DPrimitive::CAnimatedBlock>" is propagated across byte-identical bodies; this
//   is STLport's `__uninitialized_fill_n(first, n, x, __false_type)` (the fill path of vector::_M_fill_insert / resize /
//   _M_insert_overflow), returning first + n (`ret 8`: x and the empty tag on the stack, first/n in ecx/edx).
// Callees: the array member's copy constructor 0x009F66A0. The 16-byte POD has NO constructor (implicit copy: the
//   `lea ecx,[edi+10h] ; lea edx,[esi-1Ch]` block copy).
// Caller: the vector insert-range at 0x009F6ED0.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CInputEventPackage.h"
#include "stlport/fable_containers.h"
template CInputEventPackage* __fastcall std::__uninitialized_fill_n(CInputEventPackage*, unsigned int, const CInputEventPackage&, const std::__false_type&);
