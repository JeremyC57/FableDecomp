// std::_List_base<CWall>::clear() -- STLport 4.6 list clear: frees every node, then links the header node to itself
// Leaf: ?clear@?$_List_base@VCWall@@V?$allocator@VCWall@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A20E10. Callers: CSBCCorridor::Process 0x00A880C0 (Walls).
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_SB_CORRIDOR_PASS29
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/CWall.h"
#include "stlport/fable_containers.h"
template void std::_List_base<CWall, std::allocator<CWall> >::clear();
