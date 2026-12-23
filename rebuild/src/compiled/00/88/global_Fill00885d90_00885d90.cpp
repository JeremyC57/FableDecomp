// std::fill for NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight -- STLport 4.6
// Leaf: ??$fill@PAUCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@U123@@std@@YIXPAUCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@0ABU123@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00885D90, oracle length 49 bytes.
// Retail bytes:  cmp ecx,edx ; je R ; mov eax,[value] ; push regs ; (alignment pad) ; L: <copy 12 bytes [eax] -> [ecx]> ; add ecx,0xc ; cmp ecx,edx ; jne L ; pop regs ; R: ret 4
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
// The element type is private in engine/CEnvironmentThemePriorityStackEntry.h, which an explicit instantiation cannot name: the same
// model as landed 0x00885CE0.
#include "engine/CEnvironmentThemePriorityStackEntry.h"
template void __fastcall std::fill(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight*, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight*, const NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight&);
