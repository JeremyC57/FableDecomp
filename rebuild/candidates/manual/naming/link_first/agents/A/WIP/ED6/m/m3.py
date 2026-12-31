"""m3.py : maps, deque destructors, log book, comparator rows -> w/lm"""
exec(open(__import__('os').environ['S']+'/keep/ED6/m/m1.py').read().split('VEC=')[0])
def head(a,mark): t=rd(a); return t[:t.index(mark)]
M='''#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_RELATIONAL_PASS32
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_PAIR_VALUE_FORCEINLINE   // make_pair is expanded
#include "fable_string.h"
#include "stlport/fable_map.h"
%s
'''
B='''{
    std::map<CWideString, bool>::iterator i = Signatures.find(filename);
    if (i != Signatures.end())
        return (*i).second;
    bool valid = CUserProfileManager::VerifySignature(filename);
    Signatures.insert(std::make_pair(filename, valid));
    return valid;
}
#pragma optimize("y", on)   // the template instances below the row are compiled without a frame, as their homes are
'''
U='#define FABLE_RETAIL_CUSERPROFILEMANAGER_LOAD\n#include "engine/CUserProfileManager.h"\n'
wr('0047ed0a',head('0047ed0a','#include "fable_compiler.h"')+M%('#define FABLE_RETAIL_CTCBASE\n#include "engine/CTCBase.h"\n#define FABLE_RETAIL_CTCINGAMEMENU\n#define FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD\n#define FABLE_RETAIL_CTCINGAMEMENU_OPENMENU\n#include "engine/ETCInterfaceType.h"\n#include "engine/CTCInGameMenu.h"\n'+U)+'bool CTCInGameMenu::VerifySignatureCached(const CWideString& filename)\n'+B)
wr('005957d9',head('005957d9','#include "fable_compiler.h"')+M%('#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR\n#define FABLE_RETAIL_CFRONTENDMANAGER_SAVEDGAMES\n#include "engine/CFrontEndManager.h"\n'+U)+'bool NUISystem::CFrontEndManager::VerifySignatureCached(const CWideString& filename)\n'+B)

for a,inc,ty in (('0043fdc0','#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CWIDESTRING\n#include "fable_string.h"\n#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO\n#include "engine/CSubtitleRenderer.h"\n#include "stlport/fable_deque.h"\n','CSubtitleRenderer::CSetTextInfo'),
                 ('0043fe80','#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n#include "stlport/fable_deque.h"\n','std::pair<CCharString, long>')):
    h=rd(a); i=h.index('#define') if a=='0043fdc0' else h.index('class CCharString;')
    wr(a,h[:i]+inc+"""
struct T : std::_Deque_base<%s, std::allocator<%s > > {
    void dtor_%s();
};

extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)

void T::dtor_%s()
{
    if (_M_map._M_data) {
        _M_destroy_nodes(_M_start._M_node, _M_finish._M_node + 1);
        if (_M_map._M_data) free(_M_map._M_data);
    }
}
"""%(ty,ty,a,a))

t=rd('0047a8e0'); i=t.index('#include "fable_compiler.h"'); wr('0047a8e0',t[:i]+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_CHEROLOGBOOK_GIVENQUESTS
#define FABLE_RETAIL_CHEROLOGBOOK_ADDOBJECTIVETOQUEST
#include "engine/CHeroLogBook.h"

bool CHeroLogBook::AddObjectiveToQuest(unsigned long quest_id, unsigned long objective_id, const CCharString& description)
{
    CQuestObjectiveDesc objective;
    objective.QuestObjectiveCompleted = false;
    objective.SubObjectiveID = objective_id;
    if (description == "")
        objective.TextDescription = "This quest objective has no description!";
    else {
        objective.TextDescription.Sprintf("%d-", objective_id);
        objective.TextDescription += description;
    }
    for (unsigned long i = 0; i < GivenQuests.size(); ++i) {
        if (GivenQuests[i].ScriptID == quest_id) {
            GivenQuests[i].QuestSubObjectives.push_back(objective);
            break;
        }
    }
    return true;
}
''')
