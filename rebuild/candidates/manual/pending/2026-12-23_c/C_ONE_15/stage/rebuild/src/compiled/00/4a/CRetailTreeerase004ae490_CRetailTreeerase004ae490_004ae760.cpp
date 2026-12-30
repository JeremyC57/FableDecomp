// CScriptConversationManager::~CScriptConversationManager() -- not written in the class: it destroys the map Conversations (+0x00), expanded in place
// Leaf: ??1CScriptConversationManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE760, 66 bytes: _M_erase 0x004AE490 on the root, header reset, count zeroed, header node freed (0x00BFEA14).
// Name: FableWin.pdb. boost::checked_delete<CScriptConversationManager> 0x004AE810 expands the same destructor.
#include "fable_compiler.h"
#include "engine/CScriptConversationManager.h"
typedef std::_Rb_tree<long, std::pair<const long, CScriptConversation>, std::_Select1st<std::pair<const long, CScriptConversation> >, std::less<long>, std::allocator<std::pair<const long, CScriptConversation> > > CConversationTree;
namespace std { template <> void CConversationTree::_M_erase(_Rb_tree_node<pair<const long, CScriptConversation> >* node); }   // 0x004AE490 has its own row

namespace {
// Fidelity: scaffolding, not retail: a qualified call makes VC7.1 emit the implicit destructor as its own COMDAT. Never called.
void ReferenceDestructor(CScriptConversationManager* manager) { manager->CScriptConversationManager::~CScriptConversationManager(); }
}
