// __thiscall std::map<long, class CScriptConversation, struct std::less<long>, class std::allocator<struct std::pair<long const, class CScriptConversation>>>::~map<long, class CScriptConversation, struct std::less<long>, class std::allocator<struct std::pair<long const, class CScriptConversation>>>(void)
// Leaf: ??1?$map@JVCScriptConversation@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCScriptConversation@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE710
// Name: checked_delete<CScriptConversationManager> 004ae810 calls it; Ego_r member Conversations (+0).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004AE490 + pair order. Was ??1CRetailTree_erase004ae490@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004AE490 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "engine/CScriptConversation.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

template std::map<long, CScriptConversation, std::less<long >, std::allocator<std::pair<long const, CScriptConversation > > >::~map();
