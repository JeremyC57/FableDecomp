// std::__uninitialized_copy for NEnvironmentInternal::CEnvironmentThemePriorityStackEntry -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAV12@@std@@YIPAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00889300, length 90 bytes, `ret 8`.
//   and fill 0x008895F0 (Ego_r.pdb names, retail offsets). Callers: the vector regrowth/insert paths at 0x00889B89,
// Callees: vector<CThemeWeight>::vector(const vector&) @ 0x006B58F0 (the Themes member's copy constructor).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"
template NEnvironmentInternal::CEnvironmentThemePriorityStackEntry* __fastcall std::__uninitialized_copy(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, const std::__false_type&);
