// std::_Rb_tree<long, pair<const long, CScriptConversation>, ..>::clear() -- STLport 4.6: when the tree holds nodes, _M_erase of the root (0x004AE490), then
//   leftmost = header, root = 0, rightmost = header, node count = 0
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJVCScriptConversation@@@std@@U?$_Select1st@U?$pair@$$CBJVCScriptConversation@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE550, 51 bytes.
// Name: the callee 0x004AE490 is the _M_erase of this tree (it destroys a CScriptConversation at node +0x14). Was the stand-in clear_004ae550.
#include "engine/CScriptConversationManager.h"
typedef std::_Rb_tree<long, std::pair<const long, CScriptConversation>, std::_Select1st<std::pair<const long, CScriptConversation> >, std::less<long>, std::allocator<std::pair<const long, CScriptConversation> > > CConversationTree;
namespace std { template <> void CConversationTree::_M_erase(_Rb_tree_node<pair<const long, CScriptConversation> >* node); }   // 0x004AE490 has its own row
template void CConversationTree::clear();
