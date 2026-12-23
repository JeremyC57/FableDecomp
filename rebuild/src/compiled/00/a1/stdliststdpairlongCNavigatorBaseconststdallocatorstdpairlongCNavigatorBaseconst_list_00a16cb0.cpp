// std::_List_base<std::pair<long, const CNavigatorBase*>, std::allocator<std::pair<long, const CNavigatorBase*> > >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@U?$pair@JPBVCNavigatorBase@@@std@@V?$allocator@U?$pair@JPBVCNavigatorBase@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A16CB0, 62 bytes, thiscall.
// Element type: CNavigatorQueueManager::Navigators (Ego_r.pdb); called by the deleting destructor of CNavigatorManager 0x00A175A0.
// Model: explicit instantiation of the shared header (as the landed 0x00436900).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CNavigatorBase;
template std::_List_base<std::pair<long, const CNavigatorBase*>, std::allocator<std::pair<long, const CNavigatorBase*> > >::~_List_base();
