// std::__uninitialized_copy for NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PAUCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAU123@@std@@YIPAUCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAU123@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00885ca0, 56 bytes, /Gr `__fastcall` (first ecx, last edx, result and the tag on the stack), `ret 8`.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
// The element type is private in engine/CEnvironmentThemePriorityStackEntry.h, which an explicit instantiation cannot name: the same
// model as landed 0x00885CE0.
#include "engine/CEnvironmentThemePriorityStackEntry.h"
template NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight* __fastcall std::__uninitialized_copy(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight*, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight*, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight*, const std::__false_type&);
