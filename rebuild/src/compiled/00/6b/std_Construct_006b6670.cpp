// std::_Construct<CEnvironmentThemePriorityStackEntry, CEnvironmentThemePriorityStackEntry>(p, value) -- placement copy of one environment-theme stack entry
// Leaf: ??$_Construct@VCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@V12@@std@@YIXPAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@ABV12@@Z
// Retail: Fable.exe @ 0x006B6670, 65 bytes; __fastcall (ecx = the slot, edx = the value).
// Callees: the copy constructor of vector<CThemeWeight> 0x006B58F0 (the base of `CArray<CThemeWeight> Themes`, +0x08).
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#include "stlport/fable_containers.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"

template void std::_Construct(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, const NEnvironmentInternal::CEnvironmentThemePriorityStackEntry&);
