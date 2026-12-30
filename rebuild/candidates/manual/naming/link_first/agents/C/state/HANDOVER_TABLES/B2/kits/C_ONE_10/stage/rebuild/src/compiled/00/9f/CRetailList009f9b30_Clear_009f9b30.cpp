// std::_List_base::clear of the profile tree -- every entry destroyed (the children, then the name of its profile), the node freed, the end node linked to itself
// Leaf: ?clear@?$_List_base@UCProfileTreeEntry@CProfileManager@@V?$allocator@UCProfileTreeEntry@CProfileManager@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F9B30, length 80 bytes.
// The chunk label (CNavigatorQueueManager::FrameUpdate) is propagated; named by effect. Callees: free @ 0x00BFEA14, CWideString::~CWideString @ 0x0099B510. Shape: the VC7.1 `list::clear`: the successor read before the node is destroyed, the sentinel relinked to itself at the end.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPROFILEMANAGER_PROFILETREE_ONE
#include "engine/CProfileManager.h"
template void std::_List_base<CProfileManager::CProfileTreeEntry, std::allocator<CProfileManager::CProfileTreeEntry > >::clear();
