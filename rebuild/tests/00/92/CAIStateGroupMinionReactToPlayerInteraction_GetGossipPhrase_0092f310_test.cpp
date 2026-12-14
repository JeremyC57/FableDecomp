#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCENEMY_QUERIES
// CAIStateGroup_MinionReactToPlayerInteraction::GetGossipPhrase(unsigned long& gossip_group_index) -- pick a gossip line for the creature: collect every active gossip category that is for the player, allowed for the creature's village and faction and has at least one phrase the creature's dialogue voice can say (plain or "_1_5"), then choose a random category and a random phrase of it, returning its text-bank index
// Leaf: ?GetGossipPhrase@CAIStateGroup_MinionReactToPlayerInteraction@@QAE_NAAK@Z
// Inline-budget: retail expands both CCharString compares inline (0x0092F5B6 == CCharString(""), 0x0092F70D GetDialogueVoice() == ""); per-TU opt-ins FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ / _TEXT_EQ (shared header fable_string.h) reproduce that.
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOPLAYERINTERACTION_VIRTUAL_MODEL
#define FABLE_RETAIL_MINION_GETGOSSIPPHRASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_GETDIALOGUEVOICE
#define FABLE_RETAIL_CTCTALK_VOICED_GROUP_PASS24
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE

#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_MAPS
#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_BOOL_MAPS
#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_GETTERS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CCRC.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_MinionReactToPlayerInteraction.h"
#include "engine/CAIBrain.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCTalk.h"
#include "engine/CTCEnemy.h"
#include "engine/CFaction.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefString.h"
#include "engine/GFRandom.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"

#define CHECK(c) do{if(!(c)){printf("gossip check %d failed at %d\n",__LINE__,trial);exit(2);}}while(0)
static int trial, live, voiceMode, lookups, randomCalls;
static unsigned long worldSeed;
typedef std::vector<CCharString> Phrases;
typedef std::map<CCharString,Phrases> Categories;
typedef std::map<CCharString,bool> Restrictions;
Categories CTCAIScratchpad::Gossip,CTCAIScratchpad::GossipVillages,CTCAIScratchpad::GossipFactions;
Restrictions CTCAIScratchpad::ActiveGossipCategories,CTCAIScratchpad::IsGossipForPlayer;
CMainGameComponent* CMainGameComponent::PMainGameComponent;
struct GameFixture : CMainGameComponent { static void install(CMainGameComponent* p){PMainGameComponent=p;} };
CDefStringTable GDefStringTable;
inline CWideString::CWideString() : PStringData(0) {}
inline CWideString::~CWideString() {}
const char CCharString::NullChar=0;
struct TestString : CCharStringData {
    void set(const char* s) {
        struct View : CBasicString<char> {
            void attach(const char* s){PData=const_cast<char*>(s); StringLength=(unsigned long)strlen(s);DataLength=StringLength+1;UseFastExtend=false;}
        };
        static_cast<View&>(Data).attach(s);NoRefs=1;
    }
    void retain(){++NoRefs;}
    void release(){CHECK(NoRefs>0);if(!(--NoRefs)){--live;delete this;}}
};
inline CCharString::CCharString():PStringData(0){}
inline CCharString::CCharString(const char* s,long n):PStringData(0){
    CHECK(n==-1);
    if(s&&*s){TestString* p=new TestString; p->set(s);PStringData=p;++live;}
}
inline CCharString::CCharString(const CCharString& x):PStringData(x.PStringData){
    if(PStringData)static_cast<TestString*>(PStringData)->retain();
}
inline CCharString::~CCharString(){if(PStringData)static_cast<TestString*>(PStringData)->release();}
inline const CCharString& CCharString::operator=(const CCharString& x){
    if(x.PStringData)static_cast<TestString*>(x.PStringData)->retain();
    if(PStringData)static_cast<TestString*>(PStringData)->release();
    PStringData=x.PStringData;return *this;
}
template<> inline bool CBasicString<char>::operator==(const char* text) const {return strcmp(PData,text)==0;}
inline CCharString FABLE_FASTCALL operator+(const CCharString& s,const char* suffix) {
    CHECK(s=="voice" && strcmp(suffix,"_1_5")==0);
    return CCharString("voice_1_5");
}
inline unsigned long FABLE_FASTCALL CCRC::Calc(unsigned long seed,const void* bytes,unsigned long length){
    CHECK(!seed&&length==1);return *(const unsigned char*)bytes;
}
inline unsigned long CBankFile::FindIndexBySymbolCRC(unsigned long crc) const {
    CHECK(crc=='A'||crc=='B'||crc=='X');return crc=='X'?0:crc+100;
}
inline const NGameText::CTextEntry* NGameText::CDataBank::GetTextEntryFromGroup(unsigned long id,const CCharString& name,bool& found,long* last,bool pending) const {
    CHECK(!last&&!pending&&!found&&(id==165||id==166));
    ++lookups;
    CHECK(name=="voice"||name=="voice_1_5");
    found=(voiceMode==1&&name=="voice")||(voiceMode==2&&name=="voice_1_5");
    return 0;
}
inline unsigned long* CAIStateGroupBase::GetPWorldSeed()const {return &worldSeed;}
inline long FABLE_FASTCALL GFROR13(unsigned long x){++randomCalls;return (x>>13)|(x<<19);}
static CTCVillage* village;
inline CTCVillage* CTCVillageMember::GetPVillage() const{return village;}
inline CCharString CDefStringTable::GetString(long pos)const{CHECK(pos==9);return CCharString("town");}
static long* FABLE_FASTCALL villageKey(void*,void*,long* key){*key=9;return key;}
// Use the shared STLport allocator, insertion and erase routines. The shared
// rebalance declaration needs a fixture to preserve the iterator sentinel.
namespace std {
typedef _Rb_tree_node_base NodeBase;
static void promoteChild(NodeBase* parent, NodeBase*& root, bool right)
{
    NodeBase* child = right ? parent->_M_right : parent->_M_left;
    NodeBase* inner = right ? child->_M_left : child->_M_right;
    if (right) { parent->_M_right = inner; child->_M_left = parent; }
    else { parent->_M_left = inner; child->_M_right = parent; }
    if (inner) inner->_M_parent = parent;
    child->_M_parent = parent->_M_parent;
    if (root == parent) root = child;
    else if (parent == child->_M_parent->_M_left) child->_M_parent->_M_left = child;
    else child->_M_parent->_M_right = child;
    parent->_M_parent = child;
}
template<> inline void __cdecl _Rb_global<bool>::_Rebalance(NodeBase* n, NodeBase*& root)
{
    n->_M_color = false;
    while (n != root && !n->_M_parent->_M_color) {
        NodeBase* parent = n->_M_parent;
        NodeBase* top = parent->_M_parent;
        bool right = parent == top->_M_right;
        NodeBase* uncle = right ? top->_M_left : top->_M_right;
        if (uncle && !uncle->_M_color) {
            parent->_M_color = uncle->_M_color = true;
            top->_M_color = false;
            n = top;
        } else {
            if (right != (n == parent->_M_right)) {
                promoteChild(parent,root,!right);
                parent = n;
            }
            parent->_M_color = true;
            top->_M_color = false;
            promoteChild(top,root,right);
            break;
        }
    }
    root->_M_color = true;
}
}
typedef std::pair<ETCInterfaceType,CTCBase*> Component;
static void bind(unsigned char* data,Component* entries,int count) {
    Component** span=reinterpret_cast<Component**>(data+0x44);
    span[0]=entries;span[1]=span[2]=entries+count;
    for(int i=0;i<count;++i) {
        unsigned k=entries[i].first;
        data[0x20+k/8]|=1<<(k%8);
    }
}
template<class T> struct Storage {
    union { double align; unsigned char bytes[sizeof(T)]; };
    T* reset(){memset(bytes,0,sizeof(bytes));return reinterpret_cast<T*>(bytes);}
    template<class U> U& at(unsigned i){CHECK(i+sizeof(U)<=sizeof(T));return *reinterpret_cast<U*>(bytes+i);}
};
typedef CAIStateGroup_MinionReactToPlayerInteraction Group;
static Storage<Group> state;
static Storage<CAIBrain> brain;
static Storage<CThingAICreature> resident;
static Storage<CTCTalk> speaker;
static Storage<CTCEnemy> enemy;
static Storage<CTCVillageMember> member;
static Storage<CTCVillage> settlement;
static Storage<CTCAIScratchpad> scratch;
static Storage<CThing> settlementThing;
static Storage<CFaction> team;
static Storage<CMainGameComponent> game;
static Storage<NGameText::CDataBank> bank;
static unsigned long rotateStep(unsigned long seed){
    unsigned long v=9377UL*seed+9439UL;
    return v/8192UL+v*524288UL;
}
static void scenario(int n){
    ++trial;
    int enabled=n%3;n/=3;
    int player=n%3;n/=3;
    int town=n%4;n/=4;
    int side=n%4;n/=4;
    int dialogue=n%3;n/=3;
    int content=n%4;n/=4;
    voiceMode=n%3;n/=3;
    bool other=(n&1)!=0;
    CCharString key("local"),voice("voice"),faction("heroes");
    if(enabled)CTCAIScratchpad::ActiveGossipCategories[key]=(enabled==2);
    if(player)CTCAIScratchpad::IsGossipForPlayer[key]=(player==2);
    if(town)CTCAIScratchpad::GossipVillages[key].push_back(CCharString(town==2?"elsewhere":"town"));
    if(side)CTCAIScratchpad::GossipFactions[key].push_back(CCharString(side==2?"monsters":"heroes"));
    Phrases& group=CTCAIScratchpad::Gossip[key];
    if(content==1||content==3)group.push_back(CCharString("X"));
    if(content>1)group.push_back(CCharString("A"));
    if(other) {
        CCharString second("other");
        CTCAIScratchpad::Gossip[second].push_back(CCharString("B"));
        CTCAIScratchpad::ActiveGossipCategories[second]=true;
    }
    Group* g=state.reset();
    state.at<CAIBrain*>(4)=brain.reset();
    brain.at<CThingAICreature*>(0x18)=resident.reset();
    Component parts[4];int count=0;
    parts[count++]=Component(TCI_AI_SCRATCHPAD,scratch.reset());
    if(town)parts[count++]=Component(TCI_VILLAGE_MEMBER,member.reset());
    if(side)parts[count++]=Component(TCI_ENEMY,enemy.reset());
    if(dialogue)parts[count++]=Component(TCI_TALK,speaker.reset());
    for(int i=0;i<count;++i)for(int j=i+1;j<count;++j)
        if(parts[i].first>parts[j].first){Component t=parts[i];parts[i]=parts[j];parts[j]=t;}
    bind(resident.bytes,parts,count);
    void* nameFunctions[11]={0};nameFunctions[10]=reinterpret_cast<void*>(&villageKey);
    void** definition=nameFunctions;
    village=town>=2?settlement.reset():0;
    settlement.at<CThing*>(4)=settlementThing.reset();
    settlementThing.at<void*>(0x70)=&definition;
    enemy.at<CFaction*>(0x18)=side>=2?team.reset():0;
    memcpy(team.bytes,&faction,sizeof(faction));
    if(dialogue==2)memcpy(speaker.bytes+0x38,&voice,sizeof(voice));
    GameFixture::install(game.reset());
    NGameText::CDataBank* active=bank.reset();
    game.at<NGameText::CDataBank**>(0x14)=&active;
    bool local=enabled==2&&player!=1&&(!town||town==3)&&(!side||side==3)&&content>1;
    int eligible=dialogue==2&&voiceMode?int(local)+int(other):0;
    worldSeed=trial;
    unsigned long expectedSeed=worldSeed,expectedIndex=721;
    if(eligible){
        expectedSeed=rotateStep(expectedSeed);
        bool isLocal=local&&(expectedSeed%eligible)==0;
        expectedSeed=rotateStep(expectedSeed);
        expectedIndex=isLocal?(content==3&&!(expectedSeed&1)?0:165):166;
    }
    unsigned long actual=721;
    randomCalls=lookups=0;
    bool found=g->GetGossipPhrase(actual);
    CHECK(actual==expectedIndex);
    CHECK(found==(eligible&&expectedIndex>0));
    CHECK(worldSeed==expectedSeed&&randomCalls==(eligible?2:0));
    CHECK(lookups==(dialogue==2?(int(local)+int(other))*(voiceMode==1?1:2):0));
    CTCAIScratchpad::Gossip.clear();CTCAIScratchpad::GossipVillages.clear();CTCAIScratchpad::GossipFactions.clear();
    CTCAIScratchpad::ActiveGossipCategories.clear();CTCAIScratchpad::IsGossipForPlayer.clear();
}
struct VoiceFixture : Group {
    template<class T> static void require(T t) {CHECK(t!=0);}
    static void prepare() {
        require(&VoiceFixture::GetPWorldSeed);
        require(&CTCVillageMember::GetPVillage);
        require(&CDefStringTable::GetString);
        require(&GFROR13);
        require(&CCRC::Calc);
        require(&CBankFile::FindIndexBySymbolCRC);
        require(&NGameText::CDataBank::GetTextEntryFromGroup);
        CWideString empty;
        CCharString original("voice");
        CCharString joined=original+"_1_5";
        CHECK(joined=="voice_1_5");
        joined=original; CHECK(joined=="voice");
    }
};
int main(){
    VoiceFixture::prepare();
    CHECK(!live);
    for(int n=0;n<3*3*4*4*3*4*3*2;++n){scenario(n);CHECK(live==0);}
    printf("%d gossip configurations\n0092f310_TEST PASS\n",trial);return 0;
}
