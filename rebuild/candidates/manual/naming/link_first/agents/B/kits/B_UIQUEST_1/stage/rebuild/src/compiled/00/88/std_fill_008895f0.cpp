// std::fill(CEnvironmentThemePriorityStackEntry* first, CEnvironmentThemePriorityStackEntry* last, const CEnvironmentThemePriorityStackEntry& val) -- assign val to every theme-stack entry of [first, last)
// Leaf: ??$fill@PAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@V12@@std@@YIXPAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@0ABV12@@Z
// Retail: Fable.exe @ 0x008895F0, 96 bytes, `ret 4`: __fastcall (first ecx -> esi, last edx -> ebx, the value
// reference on the stack -> edi). Only call site 0x00889E95 inside the landed
// vector<CEnvironmentThemePriorityStackEntry>::_M_fill_insert 0x00889DA0, which names this body as its `fill` callee.
// Identity: the catalog's pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> is propagated;
// the element is NEnvironmentInternal::CEnvironmentThemePriorityStackEntry (Ego_r.pdb, 56 bytes there with its
// 16-byte CArray; retail 48 bytes: the 12-byte Themes array moves every later member down by 4).
// Layout (Ego_r.pdb names, retail offsets): BaseWeight +0, BaseWeightLocked +4, Themes CArray<CThemeWeight> +8
//   (operator= @ 0x00888EE0), ThemeTransitionTargetID +0x14, ThemeTransitionInitialWeight +0x18,
//   ThemeTransitionActive +0x1C, ThemeTransitionStartTime (double) +0x20, ThemeTransitionDuration +0x28.
// Shape: implicit memberwise copy assignment: dword, byte, the array assignment call (source address hoisted into ebp),
// dword, dword, byte, the double through fld/fstp qword, dword; stride 0x30.
// Model (2026-12-23): the local array and element replaced by engine/CEnvironmentThemePriorityStackEntry.h.
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"
template void __fastcall std::fill(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, const NEnvironmentInternal::CEnvironmentThemePriorityStackEntry&);
