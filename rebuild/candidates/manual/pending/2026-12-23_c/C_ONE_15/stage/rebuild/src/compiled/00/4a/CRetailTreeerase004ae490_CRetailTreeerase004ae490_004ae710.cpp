// std::map<long, CScriptConversation>::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x004AE490 on the root,
//   header reset, count zeroed, header node freed)
// Leaf: ??1?$map@JVCScriptConversation@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCScriptConversation@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE710, 66 bytes.
// Name: FableWin.pdb; the map is CScriptConversationManager::Conversations. 0x004AE760 behind it holds the same bytes and is the manager's destructor.
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "engine/CScriptConversationManager.h"
typedef std::_Rb_tree<long, std::pair<const long, CScriptConversation>, std::_Select1st<std::pair<const long, CScriptConversation> >, std::less<long>, std::allocator<std::pair<const long, CScriptConversation> > > CConversationTree;
namespace std { template <> void CConversationTree::_M_erase(_Rb_tree_node<pair<const long, CScriptConversation> >* node); }   // 0x004AE490 has its own row

template std::map<long, CScriptConversation, std::less<long>, std::allocator<std::pair<const long, CScriptConversation> > >::~map();
