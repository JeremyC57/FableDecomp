// std map<long, CScriptConversation> tree -- STLport 4.6 _tree.h iterator pre-decrement (_Rb_global::_M_decrement expanded)
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@$$CBJVCScriptConversation@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E6650, 79 bytes.
// Identity: only caller insert_unique 006e6f70; Ego_r layout CScriptConversationManager.Conversations = map<long,CScriptConversation>
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CScriptConversation.h"
template std::_Rb_tree_iterator<std::pair<long const, CScriptConversation >, std::_Nonconst_traits<std::pair<long const, CScriptConversation > > >& std::_Rb_tree_iterator<std::pair<long const, CScriptConversation >, std::_Nonconst_traits<std::pair<long const, CScriptConversation > > >::operator--();
