// std::sort over the pairs of CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > -- STLport 4.6: __introsort_loop, then the final insertion sort
// Leaf: ??$sort@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@0V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007441D0, 115 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. CTCCreatureModeManager::InitialActivate 0x0073B120 sorts its map of modes with it.
// Callees: __introsort_loop 0x00743EC0, __insertion_sort 0x00743430, __unguarded_insertion_sort_aux 0x0073D720.
// Inline-budget: /d2inlS62. Fable.exe expands the final insertion sort here. STLport has it as plain `inline` (FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_INLINE);
//    without a flag VC7.1 calls it, 70 bytes; /d2inlS61 70, /d2inlS62 115 and equal; by the other flag /d2inlT75 is not equal, /d2inlT76 is.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_INLINE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CVectorMap.h"
template void __fastcall std::sort<std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo >*, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > >(std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo >*, std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo >*, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo >);
