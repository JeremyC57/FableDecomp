// std::_List_base<CIEngine*, std::allocator<CIEngine*> >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@PAVCIEngine@@V?$allocator@PAVCIEngine@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00436900, 62 bytes, thiscall. The 5-byte jump to it at 0x00436A00 is ~list.
// Element type: CEngineManager::Engines (Ego_r.pdb: list<CIEngine*>); called by ~CEngineManager 0x00437040.
// Model: explicit instantiation of the shared header (as the landed 0x006F09D0).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CIEngine;
template std::_List_base<CIEngine*, std::allocator<CIEngine*> >::~_List_base();
