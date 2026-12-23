// std::__destroy_aux for std::pair<C3DVector, CCharString> -- STLport 4.6
// Leaf: ??$__destroy_aux@PAU?$pair@VC3DVector@@VCCharString@@@std@@@std@@YIXPAU?$pair@VC3DVector@@VCCharString@@@0@0ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x00440BD0, 36 bytes, __fastcall (first in ecx, last in edx, the __false_type tag by reference on
// element's only destructor call is ~CCharString (0x0099EAE0) on +0x0C. Callers 0x0065685D/0x006568DD (inside
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
template void __fastcall std::__destroy_aux(std::pair<C3DVector, CCharString>*, std::pair<C3DVector, CCharString>*, const std::__false_type&);
