// std::__destroy_aux<NEnvironmentInternal::CEnvironmentThemePriorityStack*>(first, last, const __false_type&) -- the destructor of every priority stack of a range
// Leaf: ??$__destroy_aux@PAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@@std@@YIXPAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B6F50, 84 bytes, `ret 4`.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. The element is that of CEnvironment::PriorityStackChannels; the callers are 0x006B7130 and 0x006B7380. Callee: free 0x00BFEA14.
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CEnvironmentThemePriorityStack.h"

template void __fastcall std::__destroy_aux<NEnvironmentInternal::CEnvironmentThemePriorityStack*>(NEnvironmentInternal::CEnvironmentThemePriorityStack*, NEnvironmentInternal::CEnvironmentThemePriorityStack*, const std::__false_type&);
