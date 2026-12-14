#include <cassert>
#include <cstdio>
#include <cstring>
#include <stddef.h>
#define FABLE_RETAIL_CROWD_STATE_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_PODIUM
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_DEED_FRAME_PASS29
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/EOpinionPostDeedType.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"


namespace {
typedef CTCCreatureGroupBoastingCrowd Crowd;
typedef Crowd::EBoastingCrowdState State;
typedef void(Crowd::*Method)(State);
Method transition;
template<Method M> struct Remember {
    Remember() {transition=M;}
    static Remember instance;
};
template<Method M> Remember<M> Remember<M>::instance;
template struct Remember<&Crowd::EnterCrowdState>;
template<class M> void require(M method) {assert(method!=0);}
template<class T> void field(void* dest,unsigned offset,T value) {
    memcpy(static_cast<unsigned char*>(dest)+offset,&value,sizeof(value));
}
template<class T> T read(const void* ptr,unsigned offset) {
    T value;
    memcpy(&value,static_cast<const unsigned char*>(ptr)+offset,sizeof(value));
    return value;
}
Crowd* group;
CThing* owner;
CThing* hero;
CWorld* world;
COpinionReactionManager* manager;
CTCHeroOpinionDeedLog* log;
const CCharString* text;
const char* current;
const char* expected;
const C3DVector* position;
unsigned clears,attaches,posts,removals,kills,worlds,strings,destroyed,positions,lookups;
long previous,returned,deed;
bool success;
struct Access : CTCBase {
    static void keep() {require(&Access::GetWorld);}
};
}
inline CWorld& CTCBase::GetWorld() const {
    assert(this==group); ++worlds; return *world;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    assert(reinterpret_cast<const unsigned char*>(this)==reinterpret_cast<const unsigned char*>(group)+0x24);
    ++lookups;
    return hero;
}
inline void CThing::Kill(bool now) {
    assert(this==owner && now);
    ++kills;
}
inline void COpinionReactionManager::ClearOpinionSource(CThing& thing,bool pop) {
    assert(this==manager && &thing==hero && pop && !attaches && !removals && !strings);
    ++clears;
}
inline void CTCHeroOpinionDeedLog::RemoveDeedStillSearchingForWitnesses(long id) {
    assert(this==log && id==previous && !strings && !posts);
    ++removals;
}
CCharString::CCharString(const char* name,long length) {
    assert(name && !*name && length==-1 && !text);
    current=name; text=this; ++strings;
}
CCharString::~CCharString() {
    assert(text==this);
    ++destroyed; text=0;
}
inline const CCharString& CCharString::operator=(const char* value) {
    assert(text==this && value && expected && !strcmp(value,expected));
    current=value; return *this;
}
inline bool CCharString::operator!=(const char* value) const {
    assert(text==this && value && !*value);
    return strcmp(current,value)!=0;
}
inline bool COpinionReactionManager::AttachOpinionSource(CThing& thing,const CCharString& name,CTCOpinionSource** result) const {
    assert(this==manager && &thing==hero && &name==text && result && expected && !strcmp(expected,current));
    assert(!posts && !destroyed);
    *result=0;
    ++attaches;
    return success;
}
inline const C3DVector& CThing::GetPos() const {
    assert(this==hero && attaches==1);
    ++positions;
    return *position;
}
inline long CTCHeroOpinionDeedLog::PostDeed(EOpinionDeedType type,const C3DVector& pos,
    const CThing* target,CThingAICreature* creature,EOpinionPostDeedType kind,bool first,bool second,
    const CFaction* faction,bool third,long last) {
    assert(this==log && type==deed && &pos==position && !target && !creature);
    assert(kind==OPINION_POST_DEED_TYPE_WITNESSES && !first && second && !faction && !third && !last);
    assert(!destroyed && positions==1);
    ++posts;
    return returned;
}

namespace {
unsigned long questStorage[sizeof(CQuestManager)/4+1]={0};
void* head[2];
void* item[2];
CCountedPointer<CQuestManager> singleton() {
    CCountedPointer<CQuestManager> pointer;
    field(&pointer,0,reinterpret_cast<CQuestManager*>(questStorage));
    return pointer;
}
void available(bool value) {
    field(questStorage,0x68,head);
    head[0]=head[1]=value ? item : head;
    item[0]=item[1]=head;
}
}
template<> CCountedPointer<CQuestManager> CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass=singleton();

int main()
{
    unsigned long block[sizeof(Crowd)/4]={0},host[256]={0},subject[256]={0},api[256]={0};
    unsigned long source[sizeof(COpinionReactionManager)/4]={0},state[sizeof(CWorld)/4]={0},pos[3]={0};
    group=reinterpret_cast<Crowd*>(block);
    owner=reinterpret_cast<CThing*>(host);
    hero=reinterpret_cast<CThing*>(subject);
    manager=reinterpret_cast<COpinionReactionManager*>(source);
    world=reinterpret_cast<CWorld*>(state);
    log=reinterpret_cast<CTCHeroOpinionDeedLog*>(api);
    position=reinterpret_cast<C3DVector*>(pos);
    field(block,4,owner); field(state,0x74,manager);
    Access::keep(); require(&CBaseIntelligentPointer::GetPItem); require(&CThing::Kill);
    require(&COpinionReactionManager::ClearOpinionSource);
    require(&CTCHeroOpinionDeedLog::RemoveDeedStillSearchingForWitnesses);
    const CCharString&(CCharString::*assign)(const char*)=&CCharString::operator=;
    bool(CCharString::*compare)(const char*) const=&CCharString::operator!=;
    require(assign); require(compare); require(&COpinionReactionManager::AttachOpinionSource);
    require(&CThing::GetPos); require(&CTCHeroOpinionDeedLog::PostDeed);
    assert(transition);
    const char* sources[]={
        "", "OPINION_SOURCE_HERO_BOASTING_ANTICIPATION",
        "OPINION_SOURCE_HERO_BOASTING_ENCOURAGEMENT","OPINION_SOURCE_HERO_BOASTING_ENCOURAGEMENT",
        "OPINION_SOURCE_HERO_BOASTING_ENCOURAGEMENT","OPINION_SOURCE_HERO_BOASTING_POST_BOAST_GOOD",
        "OPINION_SOURCE_HERO_BOASTING_POST_BOAST_EVIL","OPINION_SOURCE_HERO_BOASTING_WELL_WISHES",
        "OPINION_SOURCE_HERO_BOASTING_ILL_WISHES","OPINION_SOURCE_HERO_BOASTING_ANNOYED_NO_BOASTING",
        "OPINION_SOURCE_HERO_BOASTING_HERO_ATTACKED_CROWD",""
    };
    const long deeds[]={0,64,65,66,67,0,0,68,0,69,0,0};
    for (unsigned i=0;i<32768;++i) {
        unsigned from=i%11, next=(i/11)%12;
        bool through=(i&256)!=0, remains=(i&512)!=0;
        available(remains);
        if (through) next=2+(i/11)%3;
        bool dead=(i&1)!=0, present=(i&2)!=0;
        success=(i&4)!=0;
        previous=(i&8) ? long(i+500) : -1;
        returned=long(i+10000);
        long count=(i>>4)%4;
        block[11]=from; block[12]=through ? next : 3; block[14]=previous; block[15]=count;
        bool active=(!through || remains) && from!=10 && from!=next;
        expected=sources[next]; deed=deeds[next];
        bool added=active && *expected;
        bool reachable=active && present && !dead;
        bool posted=reachable && deed!=0;
        std::pair<ETCInterfaceType,CTCBase*> entries[3];
        entries[0].first=TCI_HERO;
        entries[1].first=TCI_HERO_OPINION_DEED_LOG;
        entries[1].second=log;
        entries[2].first=static_cast<ETCInterfaceType>(82+i%40);
        field(subject,0x28,present ? 1UL<<17 : 0UL);
        field(subject,0x91,static_cast<unsigned char>(dead));
        field(subject,0x44,entries+(i/64)%2);
        field(subject,0x48,entries+2+(i/128)%2);
        clears=attaches=posts=removals=kills=worlds=strings=destroyed=positions=lookups=0;
        if (through)
            group->OnHeroEnterBoastingArea();
        else
            (group->*transition)(static_cast<State>(next));
        assert(strings==unsigned(active) && destroyed==strings && !text);
        assert(clears==unsigned(active && count>0) && attaches==unsigned(added));
        assert(worlds==attaches+clears && kills==unsigned(active && !next));
        assert(removals==unsigned(reachable && previous!=-1));
        assert(positions==unsigned(posted) && posts==positions && (active || !lookups));
        assert(block[11]==(active ? next : from) && block[12]==(through ? next : 3));
        assert(long(block[14])==(active ? (posted ? returned : -1) : previous));
        assert(long(block[15])==count-long(clears)+long(added && success));
    }
    puts("00784260_CHAIN PASS 32768 crowd transitions");
    return 0;
}
