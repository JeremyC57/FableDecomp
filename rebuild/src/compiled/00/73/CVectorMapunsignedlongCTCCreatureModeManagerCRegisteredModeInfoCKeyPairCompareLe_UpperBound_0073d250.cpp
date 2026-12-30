// CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>::UpperBound(const unsigned long& key) const -- the first pair with a greater key
// Leaf: ?UpperBound@?$CVectorMap@KVCRegisteredModeInfo@CTCCreatureModeManager@@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@@QBEPBU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073D250, `ret 4`. Caller: CTCCreatureModeManager::AllocateMode 0x0073A8E0 (Count of CTCCreatureModeManager::RegisteredModes).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND_BODY
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCCreatureModeManager.h"
typedef CVectorMap<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> CModeMap;
template CModeMap::const_iterator CModeMap::UpperBound(const unsigned long&) const;
