"""e2.py : tree iterator rows -> w/e2"""
import os
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/e2/'"))
T={}
T['00429cfb']='''// std::_Rb_tree_iterator<std::pair<const unsigned long, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<const unsigned long, NUISystem::CUIState> > >::operator++() -- step to the in-order successor, return *this
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00429CFB, 17 bytes, thiscall; size code: push the node, call _Rb_global<bool>::_M_increment 0x004292C0, store, return this.
// Identity: STLport 4.6 _tree.h. The name is the one the caller 0x0041E6D3 already binds here; the class is NUISystem::CUIState in the PDBs.
#pragma optimize("s", on)
#include "stlport/fable_map.h"

namespace NUISystem { class CUIState; }

template std::_Rb_tree_iterator<std::pair<const unsigned long, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<const unsigned long, NUISystem::CUIState> > >&
    std::_Rb_tree_iterator<std::pair<const unsigned long, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<const unsigned long, NUISystem::CUIState> > >::operator++();
'''
T['0055e7f0']='''// CTCHeroOnlineScoreboard::IsScoreboardEmpty() -- true when no activity has a downloaded clan score
// Leaf: ?IsScoreboardEmpty@CTCHeroOnlineScoreboard@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055E7F0, 94 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb. Called by DisplayScoreboardGUI 0x00563920.
// The loop over DownloadedClanScoreboard (+0x44); the iterator's step is expanded.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // the copy of _M_increment 0x004292C0 is size code
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "fable_compiler.h"
#include "engine/CTCHeroOnlineScoreboard.h"

bool CTCHeroOnlineScoreboard::IsScoreboardEmpty()
{
    for (std::map<EOnlineScoreboardActivity, std::vector<std::pair<float, CWideString> > >::iterator it = DownloadedClanScoreboard.begin(); it != DownloadedClanScoreboard.end(); ++it)
        if (it->second.size() != 0)
            return false;
    return true;
}
'''
T['006e60f0']='''// CScriptConversationManager::FrameUpdate() -- update every running conversation in index order; the iterator steps past a conversation before its update, which can remove it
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
'''
for a,t in T.items(): wr(rd(a)[0],t)
h='rebuild/include/engine/CScriptConversationManager.h'; x=open(S+'/lanes/ED2/snap/'+h,encoding='latin1').read(); m='private:\n    std::map<long, CScriptConversation> Conversations;'; assert x.count(m)==1
wr(h,x.replace(m,'''#ifdef FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_FRAMEUPDATE
    // Opt-in (row 0x006E60F0): Ego_r.pdb + FableWin.pdb ?FrameUpdate@CScriptConversationManager@@QAEXXZ. Declaration only.
    void FrameUpdate();                                                        // 0x006E60F0
#endif
'''+m))
p,t=rd('007334f0'); i=t.index('struct _Rb_tree_node_base {'); j=t.index('struct SCombatAbilityPair {'); t=t[:i]+t[j:]
i=t.index('struct SCombatAbilityPair {'); j=t.index('\nclass CCombatManager;'); t=t[:i]+'''typedef std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> SCombatAbilityPair;
typedef std::multimap<ECombatAbilityDataType, SCombatAbilityPair> CCombatAbilityMap;   // 12 bytes, as engine/CTCCombat.h has it
'''+t[j:]
t=t.replace('#include "engine/CCountedPointer.h"\n','#define FABLE_RETAIL_STLP_MULTIMAP_BEGIN_END\n#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // the copy of _M_increment 0x004292C0 is size code\n#include "engine/CCountedPointer.h"\n#include "engine/ECombatAbilityDataType.h"\n#include "stlport/fable_map.h"\n')
wr(p,t); T['007334f0']=t
open(D+'rows','w').write('\n'.join(T)+'\n')
