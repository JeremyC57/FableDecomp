// std::__copy over CEnvironmentThemePriorityStackEntry::CThemeWeight (12 bytes, random access) -- counted forward copy, returns the advanced result
// Leaf: ??$__copy@PBUCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAU123@H@std@@YIPAUCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PBU123@0PAU123@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00885ED0, length 74 bytes.
// Form: as row 0x0074CA20 (the same template function), the types as in row 0x00885CE0.
#define FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS
#include "stlport/fable_containers.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"

typedef NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight CThemeWeight;
template CThemeWeight* __fastcall std::__copy(const CThemeWeight*, const CThemeWeight*, CThemeWeight*, const std::random_access_iterator_tag&, int*);
