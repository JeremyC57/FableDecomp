// std::_List_base<NUISystem::CEditBox*>::clear() -- STLport 4.6 list clear: frees every node, then links the header node to itself
// Leaf: ?clear@?$_List_base@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00592BA7. Callers: 0x00587847, 0x00587A41 (CTCInventory::EditBoxes) and ~_List_base 0x005931F5.
// Form: explicit instantiation of the shared template on the real element type.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NUISystem { class CEditBox; }
template void std::_List_base<NUISystem::CEditBox*, std::allocator<NUISystem::CEditBox*> >::clear();
