// std::uninitialized_fill_n for NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight -- STLport 4.6
// Leaf: ??$uninitialized_fill_n@PAUCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@IU123@@std@@YIPAUCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAU123@IABU123@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00885DD0, length 64 bytes (+ int3 padding), `ret 4`.
// Identity: the catalog label `_Fill_n<unsigned_long*,...>` is propagated from a byte twin. One caller, 0x008891B8 in the
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
// The element type is private in engine/CEnvironmentThemePriorityStackEntry.h, which an explicit instantiation cannot name: the same
// model as landed 0x00885CE0.
#include "engine/CEnvironmentThemePriorityStackEntry.h"
template NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight* __fastcall std::uninitialized_fill_n(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight*, unsigned int, const NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight&);
