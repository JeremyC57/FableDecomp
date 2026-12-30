// std::_Rb_tree<long, pair<const long, CScriptConversation>, ..>::_M_erase(node*) -- STLport 4.6: erases the right subtree (+0x0C), goes on with the left child (+0x08); the CScriptConversation at +0x14 is destroyed first
// Leaf: ?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCScriptConversation@@@std@@U?$_Select1st@U?$pair@$$CBJVCScriptConversation@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AE490, oracle length 59 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push esi ; mov esi,[esp+0Ch] ; test esi,esi ; mov ebx,ecx ; je E ; push edi ; L: mov eax,[esi+0xc] ; push eax ; mov ecx,ebx ; call _M_erase ; mov edi,[esi+0x8] ; lea ecx,[esi+0x14] ; call CScriptConversation::~CScriptConversation ; push esi ; call free ; add esp,4 ; test edi,edi ; mov esi,edi ; jne L ; pop edi ; E: pop esi ; pop ebx ; ret 4
// Name: 0x004AE7B0 (the map's erase) calls it under this name; the value destroyed at +0x14 is a CScriptConversation (destructor 0x004AE0E0).
#define FABLE_RETAIL_CSCRIPTCONVERSATION_DCSCRIPTCONVERSATION_ONE      // ~CScriptConversation 0x004AE0E0, called for each value
#include "engine/CScriptConversationManager.h"
typedef std::_Rb_tree<long, std::pair<const long, CScriptConversation>, std::_Select1st<std::pair<const long, CScriptConversation> >, std::less<long>, std::allocator<std::pair<const long, CScriptConversation> > > CConversationTree;
template void CConversationTree::_M_erase(std::_Rb_tree_node<std::pair<const long, CScriptConversation> >*);
