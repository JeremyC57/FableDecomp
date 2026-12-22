// std::_List_base<CCountedPointer<CTCCreatureModeManager::CModeBase>>::~_List_base() -- STLport 4.6 list destructor: clear, then free the header node
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@V?$allocator@V?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00742260. No caller in retail. 0x00743220 is its byte twin.
// Name: DESCRIPTIVE. The lower twin over the clear is ~_List_base and the higher one ~list, as in the landed pair 0x00743250 / 0x00743B10.
// Form: explicit instantiation of the shared template; clear is declared only, as retail calls it.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"
template std::_List_base<CCountedPointer<CTCCreatureModeManager::CModeBase>, std::allocator<CCountedPointer<CTCCreatureModeManager::CModeBase> > >::~_List_base();
