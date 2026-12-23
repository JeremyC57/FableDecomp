// __thiscall std::_Rb_tree<long, struct std::pair<long const, class CScriptConversation>, struct std::_Select1st<struct std::pair<long const, class CScriptConversation>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CScriptConversation>>>::~_Rb_tree<long, struct std::pair<long const, class CScriptConversation>, struct std::_Select1st<struct std::pair<long const, class CScriptConversation>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CScriptConversation>>>(void)
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJVCScriptConversation@@@std@@U?$_Select1st@U?$pair@$$CBJVCScriptConversation@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE6C0
// Name: checked_delete<CScriptConversationManager> 004ae810 calls it; Ego_r member Conversations (+0).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004AE490 + pair order. Was ??1CRetailTree_erase004ae490@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004AE490 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#include "engine/CScriptConversation.h"

template std::_Rb_tree<long, std::pair<long const, CScriptConversation >, std::_Select1st<std::pair<long const, CScriptConversation > >, std::less<long >, std::allocator<std::pair<long const, CScriptConversation > > >::~_Rb_tree();
