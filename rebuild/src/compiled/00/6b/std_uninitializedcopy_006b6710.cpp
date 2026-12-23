// std::__uninitialized_copy for NEnvironmentInternal::CEnvironmentThemePriorityStackEntry -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PBVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAV12@@std@@YIPAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PBV12@0PAV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6710, 90 bytes, `ret 8`.
// Callers: one site, 0x006B689A (the vector<CEnvironmentThemePriorityStackEntry> growth helper).
// Callees: CArray<CThemeWeight>::CArray(const CArray&) @ 0x006B58F0 (the STLport vector copy constructor).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"
template NEnvironmentInternal::CEnvironmentThemePriorityStackEntry* __fastcall std::__uninitialized_copy(const NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, const NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, const std::__false_type&);
