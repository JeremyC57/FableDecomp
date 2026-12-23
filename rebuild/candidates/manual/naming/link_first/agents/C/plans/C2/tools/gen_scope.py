# group P5: the row's own class put into its retail scope (NScript::<Script>[::<Entity>]), access and virtual as in the PDB name; the class body stays where it is
import json
from kits import *
I=src_index();rel=lambda a:I[a][len(W)+1:];D=inp();o=[];M=[]
def T(a):return open(I[a],encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n')
def E(a,old,new,c=1):o.append(dict(file=rel(a),row=a,old=old,new=new,count=c))
def scope(a,local,owner,cls,fns,tidy=(),fwd=None):
    """fns {old method: (new method, 'private:'|'public:', virtual)}; tidy [(old,new)] inside the class text"""
    t=T(a);m=re.search(r'^(class|struct)\s+%s\b[^;{\n]*\{[^\n]*\n(?:.*\n)*?\};'%local,t,re.M);b=m.group(0);h=re.match(r'(class|struct)\s+%s\b([^{]*)\{'%local,b)
    path=['NScript']+([owner] if owner else [])+[cls];full='::'.join(path)
    base=h.group(2).strip()
    if base and h.group(1)=='struct' and not re.search(r'public|private',base):base=re.sub(r':\s*',': public ',base)
    n='class %s%s {\npublic:'%(full,' '+base if base else '')+b[h.end():]
    for x,y in tidy:
        assert n.count(x)==1,(a,x);n=n.replace(x,y)
    for f,(g,ac,vi) in fns.items():
        k=re.findall(r'^([ \t]*)(virtual )?([^\n(]*?)\b%s(\([^\n]*)$'%re.escape(f),n,re.M);assert len(k)==1,(a,f,k)
        n=re.sub(r'^([ \t]*)(virtual )?([^\n(]*?)\b%s(\([^\n]*)$'%re.escape(f),lambda q:('private:\n' if ac=='private:' else '')+q.group(1)+('virtual ' if vi else '')+q.group(3)+g+q.group(4)+('\npublic:' if ac=='private:' else ''),n,flags=re.M)
    n=re.sub(r'\npublic:\n\};$','\n};',n)
    ol=owner and re.search(r'^(class|struct)\s+%s\b[^;{\n]*\{[^\n]*\n(?:.*\n)*?\};'%owner,t,re.M)
    if fwd:pre=fwd
    elif ol:
        q=ol.group(0);hd=re.match(r'[^{]*\{',q).group(0)
        E(a,q,'namespace NScript {\n'+hd+'\npublic:\n    class %s;'%cls+q[len(hd):]+'\n}\nusing NScript::%s;'%owner);pre=''
    elif owner and re.search(r'namespace NScript \{ class %s \{ public:'%owner,t):E(a,'namespace NScript { class %s { public:'%owner,'namespace NScript { class %s { public: class %s;'%(owner,cls));pre=''
    else:pre='namespace NScript { class %s { public: class %s; }; }\n'%(owner,cls) if owner else 'namespace NScript { class %s; }\n'%cls
    E(a,b,pre+n)
    for f,(g,_,_) in fns.items():
        k=len(re.findall(r'^(?!//)[^\s;][^\n;]*\b%s::%s\('%(local,re.escape(f)),t,re.M));assert k==1,(a,f,k)
        o.append({'file':rel(a),'row':a,'re':r'^(?!//)([^\s;][^\n;]*)?\b%s::%s\('%(local,re.escape(f)),'new':r'\g<1>%s::%s('%(full,g),'count':1})
pr='private:';pu='public:'
def P(f,ac=pr,vi=0,g=None):return {f:(g or f,ac,vi)}
scope('00cfee30','COracleTablet','CQ_AwakeningTheOracleScript','COracleTablet',P('RemoveCursedTablets'))
scope('00d3a9b0','CFH_Prisoner','CQ_FireHeartScript','CFH_Prisoner',P('MakeRoundStartComment'))
scope('00d3ace0','CFishCompOrganiser','CQ_FireHeartScript','CFH_Prisoner',P('SpeakConversationLine',g='MakeComment'))
scope('00d9ecf0','CMC_MinionGuard','CQ_MinionCampScript','CMC_MinionGuard',P('SetTarget'))
scope('00d9fd80','CFadeinSummoner','CQ_MinionCampScript','CFadeinSummoner',P('PhaseMe'))
scope('00df0b70','CQ_SecretPassageScript',None,'CQ_SecretPassageScript',P('PrisonEscape',pu))
scope('00df2090','CScript_00df2090','CQ_SummoningTheShipScript','CSTS_BriarRose',P('Init',g='FollowHero'))
E('00df9710','class CEntityScriptBase\n{\npublic:\n','class CEntityScriptBase\n{\npublic:\n    virtual ~CEntityScriptBase();\n    virtual void Main() = 0;                  // slot 1\n')
scope('00df9710','CIsAGuard','CQ_TraderConflictEvilScript','CIsAGuard',P('Main',vi=1),[(' void* VTable;','')])
scope('00e32fe0','CChunkCollectionIndicator',None,'CV_ArcheryCompetitionScript',P('OnPredicateFail',pu,g='UpdateGameScore'))
scope('00e50650','CV_BeardyBaldyScript',None,'CV_BeardyBaldyScript',P('GoTalkToBeardyBaldy',pu))
scope('00e57530','CBS_Teacher','CV_BookCollectingScript','CBS_Teacher',{**P('LookForBook'),})
scope('00e6af20','CV_ChapelOfEvilScript',None,'CV_ChapelOfEvilScript',P('WatchForAcolyteHit',pu))
scope('00e76040','CGameflowScript',None,'CV_ExposeMayorScript',P('DeclareGossipCategories',pu))
scope('00e7f7f0','CBountyHuntActivationChecker','CV_FishingCompetitionScript','CBountyHuntActivationChecker',P('RespawnFishermen'))
scope('00e7fb80','CBountyHuntActivationChecker','CV_FishingCompetitionScript','CBountyHuntActivationChecker',P('RemoveFishermen'))
scope('00e80cf0','CFishCompOrganiser','CV_FishingCompetitionScript','CFishCompOrganiser',P('SpeakConversationLine'))
scope('00e81d10','CFishCompOrganiser','CV_FishingCompetitionScript','CFishCompOrganiser',P('Initialize'))
scope('00e83990','CFisticuffsMember','CV_FisticuffsClubScript','CFisticuffsMember',P('OnPredicateFail_00e83990',vi=1,g='OnPredicateFail'),[('    long                   m_0;\n','')])
E('00e96660','class CEntityScriptBase\n{\npublic:\n','class CEntityScriptBase\n{\npublic:\n    virtual ~CEntityScriptBase();\n    virtual void Main() = 0;                  // slot 1\n')
scope('00e96660','CM_HeroInsideHouse','CV_HauntedHouseScript','CM_HeroInsideHouse',P('Main',vi=1),[('    void*                 __vftable;                    // +0x00\n','')],fwd='namespace NScript { class CV_HauntedHouseScript { public: class CM_HeroInsideHouse; void SendBodyguardsToTheRightPlace(CCharString, CCharString); }; }\n')
E('00e96660','namespace NScript { class CV_HauntedHouseScript { public: void SendBodyguardsToTheRightPlace(CCharString, CCharString); }; }\n','')
scope('00e9a270','CV_HeroDuelScript',None,'CV_HeroDuelScript',P('WatchForHeroEnteringCave',pu))
scope('00ea4de0','CLostTraderTrader','CV_LostTraderScript','CLostTraderTrader',P('MakeRandomComment'))
scope('00ed99d0','CTB_Bard','CV_TalentlessBardScript','CTB_Bard',P('GetRandomSpeech'))
scope('00efe9f0','CBenTestScriptsScript',None,'CBenTestScriptsScript',P('FadeEntityOut',pu),[('const CScriptThing* thing','const CScriptThing& thing')])
o.append({'file':rel('00efe9f0'),'row':'00efe9f0','re':r'^(void NScript::[\w:]*FadeEntityOut\(const CScriptThing)\* thing','new':r'\1& thing','count':1});E('00efe9f0','SetThingAlpha(thing,','SetThingAlpha(&thing,');E('00efe9f0','SetThingVisible(thing,','SetThingVisible(&thing,')
scope('00f079d0','CAT_BanditAlly','CQ_AmbushTradersScript','CAT_BanditAlly',P('SwitchBanditAllegience'))
# the class of 00e57530 also calls AskForBook, private in both PDBs
E('00e57530','    bool AskForBook(long book, CCharString refusal);','private:\n    bool AskForBook(long book, CCharString refusal);')
E('00e80cd0','class CGuiWindow { public:\n    char pad0[4];','namespace NScript { class CV_FishingCompetitionScript { public: class CFishCompOrganiser; }; }\nclass NScript::CV_FishingCompetitionScript::CFishCompOrganiser { public:\n    char pad0[4];')
E('00e80cd0','    int m_id;     // +0x4c\n};','    int m_id;     // +0x4c\nprivate:\n    void AbortActiveConversation();\n};')
E('00e80cd0','void __fastcall CGuiWindow_OnResize(CGuiWindow* self)','void NScript::CV_FishingCompetitionScript::CFishCompOrganiser::AbortActiveConversation()')
E('00e80cd0','    int id = self->m_id;','    int id = m_id;');E('00e80cd0','self->m_obj->','m_obj->')
for a,cl in(('00d68f00','CQ_HangingTreeEvilScript'),('00d80c30','CQ_HeroSoulsBriarScript')):
    E(a,'#include "engine/CScriptBase.h"\nstruct __declspec','#include "engine/CScriptBase.h"\nclass CScriptDataBase;\nstruct __declspec')
    t=T(a);x=re.search(r'^    CGameScriptInterface\* Game; .*\n    void\*  .*\n    CQuestScriptObject\(.*$',t,re.M).group(0)
    E(a,x,x.replace('CGameScriptInterface* Game;','CGameScriptInterfaceBase* Game;').replace('void*    ','CScriptDataBase*    ').replace('(void* data, CGameScriptInterface* game)','(CScriptDataBase* data, CGameScriptInterfaceBase& game)').replace('Game(game)','Game(&game)'))
    o.append({'file':rel(a),'row':a,'re':r'^(?!//)(.*)\b%s\(void\* data, CGameScriptInterface\* game\)'%cl,'new':r'\1%s(CScriptDataBase* data, CGameScriptInterfaceBase& game)'%cl,'count':2})
for a in('00d15170','00d18c50'):
    b=re.search(r'^struct TeleportData \{\n(?:.*\n)*?\};',T(a),re.M).group(0)
    E(a,b,'namespace NScript {\nclass CQ_BountyHuntScript { public:\n'+re.sub('^','    ',b,flags=re.M)+'\n};\n}\nusing NScript::CQ_BountyHuntScript;\ntypedef CQ_BountyHuntScript::TeleportData TeleportData;')
b=re.search(r'^struct CCrateTeamManager \{\n(?:.*\n)*?\};',T('00cdb3c0'),re.M).group(0)
E('00cdb3c0',b,'namespace NScript { class CQ_OrchardFarmRaidScript { public: class CCrateTeamManager; }; }\n'+b.replace('struct CCrateTeamManager {','class NScript::CQ_OrchardFarmRaidScript::CCrateTeamManager { public:'))
E('00cdb3c0','\nCCrateTeamManager::~CCrateTeamManager()','\nNScript::CQ_OrchardFarmRaidScript::CCrateTeamManager::~CCrateTeamManager()')
L='namespace std { template <class T> class allocator; }\n'
E('00da0d90','namespace std {\nstruct _List_node_base {','namespace std {\ntemplate <class T> class allocator;\nstruct _List_node_base {')
E('00da0d90','template <class T> class list {','template <class T, class A = allocator<T> > class list {')
E('00da0c40','template <class T> struct list { void* _M_node; };      // STLport list (retail 4 bytes)','namespace std {\ntemplate <class T> class allocator;\ntemplate <class T, class A = allocator<T> > class list { public: void* _M_node; };      // STLport list (retail 4 bytes)\n}\nusing std::list;')
b=re.search(r'^struct CListNode_CScriptThing \{\n(?:.*\n)*?\};\nstruct CRetailList_CScriptThing \{.*\n(?:.*\n)*?\};',T('00da0e40'),re.M).group(0)
E('00da0e40',b,'''namespace std {
template <class T> class allocator;
template <class T> struct _List_node {
    _List_node* _M_next;                           // +0x00
    _List_node* _M_prev;                           // +0x04
    T           _M_data;                           // +0x08
};
template <class T, class A = allocator<T> > class list { public:   // STLport list (retail 4 bytes)
    _List_node<T>* _M_node;                        // the header
    bool empty() const { return _M_node->_M_next == _M_node; }
    unsigned int size() const;                     // 0x00DA0ED0 (out of line in this module)
    _List_node<T>* begin() const { return _M_node->_M_next; }
    _List_node<T>* end() const { return _M_node; }
};
}''')
E('00da0e40','GetRandomSpawnPoint(CRetailList_CScriptThing& points,','GetRandomSpawnPoint(const std::list<CScriptThing>& points,',2);E('00da0e40','CListNode_CScriptThing* it','std::_List_node<CScriptThing>* it')
json.dump(M,open(ME+'/tmp/P5.names.json','w'))
with open(ME+'/edits/P5.jsonl','w') as f:
    for e in o:f.write(json.dumps(e)+'\n')
