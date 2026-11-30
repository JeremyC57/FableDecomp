#pragma optimize("s",on)
// Leaf: ?IsConversationActive@CGameScriptInterface@@UBE_NJ@Z
// NF558 (2026-11-30, callee NAME_FIX R499-2): retail `mov eax,[ecx+4] ; mov ecx,[eax+7Ch] ; jmp 0x006E5660`: the world's script
//   conversation manager (CWorld PScriptConversationManager +0x7C, the inline ?GetScriptConversationManager@CWorld@@QAEAAVCScriptConversationManager@@XZ
//   the landed sibling 0x008907C0 reads) and CScriptConversationManager::IsConversationActive (Ego_r 0x008CD600 jmp
//   ?IsConversationActive@CScriptConversationManager@@QBE_NJ@Z; FableWin 0x02A8A460 calls GetScriptConversationManager then it).
//   Respelled inside HEAD's row-local model (R522-7): the manager class and member were CDisplayManager::CopyBackBufferToTexture (a
//   propagated label); HEAD's other row-local names are kept.
class CScriptConversationManager
{
public:
    bool IsConversationActive(long conversationID) const;           // 0x006E5660 (Ego_r / FableWin QBE)
};

class CGameSubSystem
{
public:
    char pad00[0x7C];
    CScriptConversationManager* m_ConversationManager; // 0x7C (CWorld PScriptConversationManager)
};

class CGameScriptInterface
{
public:
    CGameSubSystem* m_Sub; // 0x04 (vptr occupies 0x00)
    virtual bool IsConversationActive(long conversationID) const;
};

bool CGameScriptInterface::IsConversationActive(long conversationID) const
{
    return m_Sub->m_ConversationManager->IsConversationActive(conversationID);
}
