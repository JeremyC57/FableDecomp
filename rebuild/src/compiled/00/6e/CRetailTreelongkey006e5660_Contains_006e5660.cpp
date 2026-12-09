// CScriptConversationManager::IsConversationActive(long) const -- true when the conversation index is in the Conversations map (find() != end())
// Leaf: ?IsConversationActive@CScriptConversationManager@@QBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E5660, length 48 bytes, `ret 4`.
// Name (DEF64, PRIORITY nfb21 / D-NFB17-1): Ego_r.pdb + FableWin.pdb ?IsConversationActive@CScriptConversationManager@@QBE_NJ@Z; the landed
//   caller 0x008907D0 (CGameScriptInterface::IsConversationActive, a tail call on the world's conversation manager) already binds that
//   spelling here. Was the made-up ?Contains@CRetailTree_longkey_006e5660@@QAEJJ@Z (a class named by shape and address).
// Callees: the STLport const member-template find of map<long, CScriptConversation> @ 0x006E69E0 (iterator through a hidden pointer, key by
//   reference); FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE, declaration only.
// Shape: the one-word frame holds the returned iterator; end() reads the header node pointer at +0 of the manager (Conversations is its first
//   member, `mov esi,ecx`); the key's argument slot is what find receives.
#define FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_ISCONVERSATIONACTIVE
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#include "engine/CScriptConversationManager.h"

bool CScriptConversationManager::IsConversationActive(long conversation) const
{
    std::map<long, CScriptConversation>::const_iterator it = Conversations.find(conversation);
    return it != Conversations.end();
}
