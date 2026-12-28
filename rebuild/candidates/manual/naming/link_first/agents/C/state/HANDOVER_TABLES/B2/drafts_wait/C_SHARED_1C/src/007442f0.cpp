// CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo >::Update() -- sorts the pairs by key if something was put in since the last time (Dirty)
// Leaf: ?Update@?$CVectorMap@KVCRegisteredModeInfo@CTCCreatureModeManager@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007442F0, 32 bytes, thiscall.
// Name: FableWin.pdb and Ego_d.pdb. Its one callee is std::sort of these pairs 0x007441D0; CTCCreatureModeManager::InitialActivate 0x0073B120 sorts its map of modes with it.
// Callees: sort 0x007441D0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo > >::Update();
