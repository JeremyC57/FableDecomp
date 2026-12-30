// void std::__partial_sort<std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> *, std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>>(std::pair<unsigned long, CTCCreatureModeManager::C
// Leaf: ??$__partial_sort@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@U12@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@000V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743470, 107 bytes, `ret 0Ch` (link-time __fastcall: first in ecx, middle in edx,
//   then last, the value-type tag pointer and the empty comparator on the stack).
// Callees: __make_heap(first, middle, comp, 0, 0) @ 0x0073DF30, __adjust_heap @ 0x0073D7C0 (landed; the inlined
//   __pop_heap), sort_heap @ 0x007423D0 (landed, `ret 4`).
// Caller: __introsort_loop 0x00743EC0 (its depth-limit fallback `partial_sort(first, last, last, comp)`).
// Label: the manifest's "PriorityQueue_Heap_Insert" is descriptive; the body is STLport `__partial_sort`.
// Element: the 8-byte pair of the CTCCreatureModeManager mode registry (CVectorMap<unsigned long, CRegisteredModeInfo>).
// Shape: STLport `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first))
//   __pop_heap(first, middle, i, T(*i), comp, DISTANCE_TYPE(first)); sort_heap(first, middle, comp);` -- the
//   comparator dword stays in ebp, `last` is re-read from its slot; in the inlined __pop_heap the value (already in
//   edx/ecx from the compare) is built in the argument slot after `*i = *first`, the length is (middle - first) >> 3.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"

typedef std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> TModePair;
template void __fastcall std::__partial_sort(std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>*, std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>*, std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>*, std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>*, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>);
