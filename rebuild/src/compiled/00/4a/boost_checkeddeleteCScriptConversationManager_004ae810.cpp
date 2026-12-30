// boost::checked_delete<CScriptConversationManager>(CScriptConversationManager* x) -- deletes the world's script conversation manager: clears and frees its conversation map, then the object
// Leaf: ??$checked_delete@VCScriptConversationManager@@@boost@@YIXPAVCScriptConversationManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE810, 79 bytes, `__fastcall`.
// Identity: FableWin.pdb. Callers: the boost::scoped_ptr<CScriptConversationManager> destructor 0x004AE860 and reset 0x004AE870.
// Callees: map<long, CScriptConversation>::_M_erase 0x004AE490, free 0x00BFEA14 (the map header), operator delete 0x00BFE9BC.
#include "engine/CScriptConversationManager.h"
typedef std::_Rb_tree<long, std::pair<const long, CScriptConversation>, std::_Select1st<std::pair<const long, CScriptConversation> >, std::less<long>, std::allocator<std::pair<const long, CScriptConversation> > > CConversationTree;
namespace std { template <> void CConversationTree::_M_erase(_Rb_tree_node<pair<const long, CScriptConversation> >* node); }   // 0x004AE490 has its own row
namespace boost {
template <class T> void __fastcall checked_delete(T* x)
{
    typedef char type_must_be_complete[sizeof(T)];
    delete x;
}
template void __fastcall checked_delete<CScriptConversationManager>(CScriptConversationManager* x);
}
