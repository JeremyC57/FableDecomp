// std::_Rb_tree<FRONTEND_SCREEN, pair<FRONTEND_SCREEN const, NUISystem::CComponent*> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@W4FRONTEND_SCREEN@@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4FRONTEND_SCREEN@@@3@V?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059AD64, 45 bytes, compiled for size.
// Identity (best evidence, one source): the only caller, the landed clear() 0x0059AF2A, binds this name; CFrontEndManager::m_mapScreens (Ego_r.pdb).
//   No PDB name set lists STLport instances. Was the stand-in ?BuildTreeArray@Tree@@QAEXPAUNode@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/FRONTEND_SCREEN.h"
namespace NUISystem { class CComponent; }
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<FRONTEND_SCREEN, std::pair<FRONTEND_SCREEN const, NUISystem::CComponent*>, std::_Select1st<std::pair<FRONTEND_SCREEN const, NUISystem::CComponent*> >, std::less<FRONTEND_SCREEN>, std::allocator<std::pair<FRONTEND_SCREEN const, NUISystem::CComponent*> > >::_M_erase(std::_Rb_tree_node<std::pair<FRONTEND_SCREEN const, NUISystem::CComponent*> >*);
