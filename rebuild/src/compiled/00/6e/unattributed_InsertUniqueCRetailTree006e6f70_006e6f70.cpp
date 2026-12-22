// std map<long, CScriptConversation> tree -- STLport 4.6 _tree.c insert_unique(const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJVCScriptConversation@@@std@@U?$_Select1st@U?$pair@$$CBJVCScriptConversation@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBJVCScriptConversation@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBJVCScriptConversation@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E6F70.
// Identity: calls the iterator operator-- 0x006E6650; type as in the row of that iterator
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CScriptConversation.h"
template std::pair<std::_Rb_tree_iterator<std::pair<long const, CScriptConversation >, std::_Nonconst_traits<std::pair<long const, CScriptConversation > > >, bool> std::_Rb_tree<long, std::pair<long const, CScriptConversation >, std::_Select1st<std::pair<long const, CScriptConversation > >, std::less<long >, std::allocator<std::pair<long const, CScriptConversation > > >::insert_unique(const std::pair<long const, CScriptConversation >&);
