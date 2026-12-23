// std::__copy_backward for NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight -- STLport 4.6
// Leaf: ??$__copy_backward@PAUCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAU123@H@std@@YIPAUCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAU123@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00885E60, oracle length 76 bytes.
// Retail bytes:  push esi ; mov esi,edx ; sub edx,ecx ; (divide by 12) ; test eax,eax ; jle Z ; push ebx ; mov ecx,eax ; mov eax,[result] ; push edi ; L: sub esi,0xc ; sub eax,0xc ; dec ecx ; (block copy of 12 bytes from [esi] to [eax]) ; jne L ; pop edi ; pop ebx ; pop esi ; ret 0Ch ; Z: mov eax,[result] ; pop esi ; ret 0Ch
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
// The element type is private in engine/CEnvironmentThemePriorityStackEntry.h, which an explicit instantiation cannot name: the same
// model as landed 0x00885CE0.
#include "engine/CEnvironmentThemePriorityStackEntry.h"
template NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight* __fastcall std::__copy_backward(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight*, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight*, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight*, const std::random_access_iterator_tag&, int*);
