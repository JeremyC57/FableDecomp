// std::__destroy_aux for CInputEventPackage -- STLport 4.6: run the destructor of every element of [first, last)
// Leaf: ??$__destroy_aux@PAVCInputEventPackage@@@std@@YIXPAVCInputEventPackage@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F6E00, length 75 bytes, `ret 4`.
// Callers: the landed CInputManager::~CInputManager 0x009F5C80 (its LoadedEventPackages vector) and 0x009F6F88 (vector insert-range 0x009F6ED0).
// Callees: CInputEvent::~CInputEvent @ 0x00A03B30 (an out-of-line empty destructor), free @ 0x00BFEA14.
// Identity: the catalog label `_Uninit_copy<_Vector_const_iterator<..unsigned int..>, ...>` is propagated (`ret 4` with no
//   destination is the STLport destroy helper, GOTCHAS chunk 358). Ego_r.pdb CInputEventPackage: Events
//   vector<CInputEvent> +0x00, TimeStamp +0x0C (retail 12-byte vector), Checksum +0x10, MousePos +0x20, JoystickPos +0x28
//   = 0x30 bytes; CInputEvent is 0x34 bytes. Only Events has a non-trivial destructor.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CInputEventPackage.h"
#include "stlport/fable_containers.h"
template void __fastcall std::__destroy_aux(CInputEventPackage*, CInputEventPackage*, const std::__false_type&);
