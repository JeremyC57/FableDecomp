// std::__insertion_sort over the pairs of CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > -- STLport 4.6: insertion sort with a lower bound
// Leaf: ??$__insertion_sort@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@0V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00743430, 62 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. It belongs to std::sort of these pairs 0x007441D0; CTCCreatureModeManager::InitialActivate 0x0073B120 sorts its map of modes with that.
// Callees: __linear_insert 0x00742360.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TElement;
typedef CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TCompare;
template void __fastcall std::__insertion_sort(TElement*, TElement*, TCompare);
