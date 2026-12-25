// void std::__destroy_aux<NEnvironmentInternal::CEnvironmentThemePriorityStack *>(NEnvironmentInternal::CEnvironmentThemePriorityStack *, NEnvironmentInternal::CEnvironmentThemePriorityStack *, std::__false_type const &)
// Leaf: ??$__destroy_aux@PAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@@std@@YIXPAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6F50, length 84 bytes, `ret 4`.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CEnvironmentThemePriorityStack.h"

namespace std {
template void __fastcall __destroy_aux(NEnvironmentInternal::CEnvironmentThemePriorityStack*, NEnvironmentInternal::CEnvironmentThemePriorityStack*, const __false_type&);
}
