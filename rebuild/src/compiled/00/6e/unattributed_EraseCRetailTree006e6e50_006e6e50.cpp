// std::map<long, CScriptConversation>::erase(iterator position) -- STLport 4.6 erase of one node: unlink and rebalance, destroy the value, free the node, --count
// Leaf: ?erase@?$map@JVCScriptConversation@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCScriptConversation@@@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBJVCScriptConversation@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E6E50, 66 bytes, thiscall, `ret 4` (the iterator by value). No code of Fable.exe calls it.
// Identity (best evidence): the map's erase of map<long, CScriptConversation> (the only container of CScriptConversation in Ego_r.pdb,
//   CScriptConversationManager::Conversations); the landed 0x006E6DD0 is the tree's. A unit that erases from this map writes the tree's first and then the map's, with these 66
//   bytes each, and expands the call, as RemoveConversation 0x006E5990 does; no code of Fable.exe calls either. No PDB name set lists STLport instances.
//   Was the stand-in ?Erase_CRetailTree_006e6e50@CRetailTree_006e6e50@@QAEKPAUSNode@1@@Z.
// Callees: _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E (cdecl), CScriptConversation::~CScriptConversation 0x004AE0E0 (the value at +0x14), free 0x00BFEA14.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CScriptConversation.h"
#include "stlport/fable_map.h"
template void std::map<long, CScriptConversation>::erase(std::map<long, CScriptConversation>::iterator);
