// void std::sort_heap<std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> *, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>>(std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> *, std::pair<unsigned long, CTCCreatureModeManager::CReg
// Leaf: ??$sort_heap@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@0V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007423D0, oracle length 96 bytes.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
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
template void __fastcall std::sort_heap(std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>*, std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>*, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>);
