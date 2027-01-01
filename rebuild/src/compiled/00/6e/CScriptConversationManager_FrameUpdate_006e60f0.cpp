// CScriptConversationManager::FrameUpdate() -- update every running conversation in index order; the iterator steps past a conversation before its update, which can remove it
// Leaf: ?FrameUpdate@CScriptConversationManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E60F0, 83 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CScriptConversation::FrameUpdate 0x006E5A00.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // the copy of _M_increment 0x004292C0 is size code
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_FRAMEUPDATE
#include "stlport/fable_containers.h"
#include "engine/CScriptConversationManager.h"

void CScriptConversationManager::FrameUpdate()
{
    std::map<long, CScriptConversation>::iterator it = Conversations.begin();
    while (it != Conversations.end()) {
        CScriptConversation& conversation = it->second;
        ++it;
        conversation.FrameUpdate();
    }
}
