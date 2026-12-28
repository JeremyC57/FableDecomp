// std::__introsort_loop over the pairs of CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > -- STLport 4.6: quicksort down to 16 elements, heap sort when the depth is used up
// Leaf: ??$__introsort_loop@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@U12@HV?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@00HV?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00743EC0, 196 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. It belongs to std::sort of these pairs 0x007441D0; CTCCreatureModeManager::InitialActivate 0x0073B120 sorts its map of modes with that.
// Callees: __unguarded_partition 0x0073DE50, __partial_sort 0x00743470.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TElement;
typedef CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TCompare;
template void __fastcall std::__introsort_loop(TElement*, TElement*, TElement*, int, TCompare);
