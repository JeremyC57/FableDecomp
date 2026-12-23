// std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>::_M_fill_insert -- STLport 4.6
// Leaf: ?_M_fill_insert@?$vector@UCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@V?$allocator@UCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@@std@@@std@@QAEXPAUCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@IABU345@@Z
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (opt-ins taken from the callees retail reaches).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
// The element type is private in engine/CEnvironmentThemePriorityStackEntry.h, which an explicit instantiation cannot name: the same
// model as landed 0x00885CE0.
#include "engine/CEnvironmentThemePriorityStackEntry.h"
template void std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>::_M_fill_insert(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight*, unsigned int, const NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight&);
