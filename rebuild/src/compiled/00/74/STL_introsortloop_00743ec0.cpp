// std::__introsort_loop(pair<unsigned long,CTCCreatureModeManager::CRegisteredModeInfo>* first, pair<unsigned long,CTCCreatureModeManager::CRegisteredModeInfo>* last, pair<unsigned long,CTCCreatureModeManager::CRegisteredModeInfo>*, int depth_limit, CKeyPairCompareLess comp) -- quicksort the mode-registry entries around a median-of-three pivot until the runs are 16 or shorter, falling back to a heap sort at the depth limit
// Leaf: ??$__introsort_loop@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@U12@HV?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@00HV?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743EC0, 196 bytes, `ret 0Ch` (link-time __fastcall: first in ecx, last in edx,
//   then the value-type tag pointer, the depth limit and the empty comparator on the stack).
// Callees: __unguarded_partition(first, last, pivot, comp) @ 0x0073DE50 (__fastcall, `ret 0Ch`), itself (the right
//   half), __partial_sort @ 0x00743470 (the depth-limit fallback).
// Caller: the landed sort 0x007441D0.
// Label: the manifest's "Sort_IntrosortPhase" is descriptive; the body is STLport `__introsort_loop`.
// Element: the 8-byte pair of the CTCCreatureModeManager mode registry (CVectorMap<unsigned long, CRegisteredModeInfo>).
// Shape: STLport `while (last - first > __stl_threshold) { if (depth_limit == 0) { partial_sort(first, last, last, comp);
//   return; } --depth_limit; cut = __unguarded_partition(first, last, T(__median(*first, *(first + (last - first)/2),
//   *(last - 1), comp)), comp); __introsort_loop(cut, last, (T*)0, depth_limit, comp); last = cut; }` -- the length test
//   is the byte form (`and -8 ; cmp 80h`), the depth limit is decremented in its argument slot, __median returns a
//   reference (the three keys in ecx/edx/ebp, the chosen address in eax) and the pivot copy is built in the argument slot.
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"

template void __fastcall std::__introsort_loop(std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>*, std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>*, std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>*, int, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>);
