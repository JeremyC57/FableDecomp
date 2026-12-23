// std::_List_base<CNavQuadTreeMap, std::allocator<CNavQuadTreeMap> >::~_List_base() -- clear (out of line 0x00A17390), then free the sentinel node
// Leaf: ??1?$_List_base@VCNavQuadTreeMap@@V?$allocator@VCNavQuadTreeMap@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A17570, 25 bytes, thiscall
// Element type: CNavigatorManager::QuadTrees +0x24 (Ego_r.pdb), destroyed by the deleting destructor 0x00A175A0.
// Model: explicit instantiation of the shared header, clear declared only (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
class CNavQuadTreeMap;
#include "stlport/fable_containers.h"
template std::_List_base<CNavQuadTreeMap, std::allocator<CNavQuadTreeMap> >::~_List_base();
