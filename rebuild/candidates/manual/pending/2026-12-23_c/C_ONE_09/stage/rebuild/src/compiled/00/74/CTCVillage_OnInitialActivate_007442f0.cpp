// Byte-exact reconstruction of CTCVillage::OnInitialActivate @ 0x004bbbe0
// Leaf: ?Update@?$CVectorMap@KVCRegisteredModeInfo@CTCCreatureModeManager@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@@QAEXXZ
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CVECTORMAP_SORT_INLINE_FORCE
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

template void CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>::Update();
