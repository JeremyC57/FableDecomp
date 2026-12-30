// std::_Rb_tree<long, pair<const long, CScriptConversation>, ..>::~_Rb_tree() -- STLport 4.6: clear() expanded (_M_erase 0x004AE490 on the root, header reset,
//   count zeroed), then the header node is freed (0x00BFEA14)
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJVCScriptConversation@@@std@@U?$_Select1st@U?$pair@$$CBJVCScriptConversation@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE6C0, 66 bytes.
// Name: of three equal bodies over this callee this is the lowest; VC7.1 writes a called function before its caller, and ~map 0x004AE710 calls ~_Rb_tree,
//   the manager's destructor 0x004AE760 calls ~map. The three had one stand-in name, CRetailTree_erase004ae490.
#include "engine/CScriptConversationManager.h"
typedef std::_Rb_tree<long, std::pair<const long, CScriptConversation>, std::_Select1st<std::pair<const long, CScriptConversation> >, std::less<long>, std::allocator<std::pair<const long, CScriptConversation> > > CConversationTree;
namespace std { template <> void CConversationTree::_M_erase(_Rb_tree_node<pair<const long, CScriptConversation> >* node); }   // 0x004AE490 has its own row
template CConversationTree::~_Rb_tree();
