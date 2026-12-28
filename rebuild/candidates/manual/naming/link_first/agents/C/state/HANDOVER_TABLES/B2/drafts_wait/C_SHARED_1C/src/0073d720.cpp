// std::__unguarded_insertion_sort_aux over the pairs of CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > -- STLport 4.6: inserts each element of the range without a lower bound
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@U12@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@00V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073D720, 73 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. It belongs to std::sort of these pairs 0x007441D0; CTCCreatureModeManager::InitialActivate 0x0073B120 sorts its map of modes with that.
// Callees: none.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CVectorMap.h"
typedef std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TElement;
typedef CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > TCompare;
template void __fastcall std::__unguarded_insertion_sort_aux(TElement*, TElement*, TElement*, TCompare);
