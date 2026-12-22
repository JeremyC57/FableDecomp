// std::_List_base<CWall>::~_List_base() -- clear (expanded), free the head node
// Leaf: ??1?$_List_base@VCWall@@V?$allocator@VCWall@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A21250.
// Identity: landed push_back<CWall> 0x00A88B10 and Ego_r.pdb CSBCCorridor::Walls list<CWall>; the CSBCCorridor deleting destructor 0x00A22330 (symbol map P1) calls it.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_SB_CORRIDOR_PASS29
#include "stlport/fable_containers.h"
#include "engine/CWall.h"
template std::_List_base<CWall, std::allocator<CWall> >::~_List_base();
