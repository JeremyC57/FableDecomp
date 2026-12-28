// std::__final_insertion_sort over the pairs of CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > -- STLport 4.6: the last pass of sort: insertion sort of the first 16 elements, the others one by one without a lower bound
// Leaf: ??$__final_insertion_sort@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@0V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00743B70, 71 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. It stands between the helpers of std::sort of these pairs 0x007441D0 and calls two of them; nothing in Fable.exe calls it, because 0x007441D0 expands it.
// Callees: __insertion_sort 0x00743430, __unguarded_insertion_sort_aux 0x0073D720.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TElement;
typedef CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TCompare;
template void __fastcall std::__final_insertion_sort(TElement*, TElement*, TCompare);
