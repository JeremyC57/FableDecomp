// std::__uninitialized_copy for CInputEventPackage -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAVCInputEventPackage@@PAV1@@std@@YIPAVCInputEventPackage@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F6C00, length 130 bytes (`ret 8`).
// Identity: catalog `_Move<CTCCameraPointScriptedSpline::CKeyCamera*>` is propagated (placement copy, 0x30 stride; CKeyCamera
//   is 0x38). The element is the 0x30-byte record of the landed `__uninitialized_fill_n` 0x009F6C90 in the same TU.
// Callees: the array member's copy constructor 0x009F66A0. Caller: the vector insert-range 0x009F6ED0 (two calls).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CInputEventPackage.h"
#include "stlport/fable_containers.h"
template CInputEventPackage* __fastcall std::__uninitialized_copy(CInputEventPackage*, CInputEventPackage*, CInputEventPackage*, const std::__false_type&);
