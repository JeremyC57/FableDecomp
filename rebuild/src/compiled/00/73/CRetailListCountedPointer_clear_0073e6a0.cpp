// std::_List_base<CCountedPointer<CTCCreatureModeManager::CModeBase>>::clear() -- STLport 4.6 list clear: frees every node, then links the header node to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@V?$allocator@V?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073E6A0. Callers: the CTCCreatureModeManager rows 0x0073AE70, 0x0073AEA0, 0x0073B0D0 (PModes) and the destructor twins 0x00742260, 0x00743220.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"
template void std::_List_base<CCountedPointer<CTCCreatureModeManager::CModeBase>, std::allocator<CCountedPointer<CTCCreatureModeManager::CModeBase> > >::clear();
