#if defined(FABLE_OPINION_MODEL_ONLY)
// Model-only. Exercise the selected method body against deterministic opinion,
// faction, and timing fixtures. The linked retail object has external game owners.
#include <stdio.h>
#include <stdlib.h>
#include <list>
#include <string.h>

namespace Fixture {
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_OPINION_SELECTION_PASS30
#include "engine/EOpinionReactionType.h"
#include "engine/EOpinionAttitudeType.h"
#define FABLE_RETAIL_ASSERT(x) ((void)0)
static void check(bool b){if(!b)abort();}
enum { N=OPINION_REACTION_TYPE_LAST, THING_TYPE_AI_CREATURE=7 };
struct CFaction { const char* GetInstantiationName() const{return "Village";} };
static CFaction faction;
struct CTCEnemy {bool ally;bool IsAlliedWithFaction(const CFaction* f) const {check(f==&faction);return ally;}};
struct CTCWife {
    bool court;
    bool IsCourtableAndNotBlockingIt() const{return court;}
    bool IsMarriedToThePlayer() const{return false;}
};
struct CTCCreatureOpinionOfHero {
    bool enabled[N];
    EOpinionAttitudeType forced;
    long last;
    EOpinionAttitudeType GetForcedAttitude() const{return forced;}
    bool IsAttitudeEnabled(EOpinionAttitudeType a) const{check(a<18);return enabled[a];}
    bool IsReactionEnabled(EOpinionReactionType a) const{check(a>=18);return enabled[a];}
    long GetLastOpinionReactionFrame() const{return last;}
};
struct CThing {
    CTCEnemy* enemy; CTCWife* wife; CTCCreatureOpinionOfHero* opinion;
    bool ai;
    unsigned GetType() const{return ai?THING_TYPE_AI_CREATURE:0;}
    bool PeekTC(const CTCEnemy** out) const{return (*out=enemy)!=0;}
    bool PeekTC(const CTCWife** out) const{return (*out=wife)!=0;}
    bool PeekTC(const CTCCreatureOpinionOfHero** out) const{return (*out=opinion)!=0;}
};
struct CThingAICreature:CThing {};
static const CThingAICreature* expectedAI;
const CThingAICreature* GFDebugPDynamicCast(const CThing* p,const CThingAICreature*){check(p->ai);return static_cast<const CThingAICreature*>(p);}
struct COpinionSet {bool filled;COpinionSet():filled(false){}};
struct FactionRef {CFaction* p;CFaction* Get()const{return p;}CFaction* operator->()const{return p;}};
struct CTCOpinionSource {
    FactionRef restrict;bool reversed,nonstop,enabled[N];CThing parent;
    FactionRef PeekRestrictToFactionAndAllies() const{return restrict;}
    bool PeekRestrictToFactionIsReversed() const{return reversed;}
    bool IsReactNonstop() const{return nonstop;}
    const bool* PeekReactionFlags() const{return enabled;}
    const CThing& GetParentThing() const{return parent;}
};
struct CReactionFrequencyTraits {
    float scale;
    float CalculateWeight(const CThingAICreature* ai){check(ai==expectedAI);return scale;}
};
struct CReactionMatch {
    unsigned ReactionType;float score;
    float Match(const COpinionSet& o){check(o.filled);return score;}
};
struct Definition {std::list<CReactionMatch*> Matches; CReactionFrequencyTraits* FrequencyTraits[N];CReactionFrequencyTraits* FrequencyTraitsHigh[N];};
struct FactionManager { const CFaction* GetPFaction(const char* n){check(!strcmp(n,"Village"));return &faction;} };
struct Player {CThing target;const CThing* GetPControlledCreature()const{return &target;}};
struct CWorld {
    static long frame;Player p;FactionManager f;
    static long GetFrame(){return frame;}
    const Player* PeekMyPlayer()const{return &p;}
    FactionManager& GetFactionManager(){return f;}
};
long CWorld::frame=100;
struct CMainGameComponent {
    CWorld world;
    static CMainGameComponent* Get(){static CMainGameComponent game;return &game;}
    CWorld& GetWorld(){return world;} const CWorld& PeekWorld()const{return world;}
};
struct COpinionReactionManager {
    bool FurtherReactionsBlocked;long ReactionReenableFrame,PreReactionDelaySeconds[N];
    EOpinionAttitudeType AttitudeCondition[N],attitude; mutable bool ReactionFlagsTemp[N];
    Definition* PDef;
    EOpinionAttitudeType GetAttitudeType(const CThing&,const CTCOpinionSource*)const{return attitude;}
    void GetOpinions(const CTCCreatureOpinionOfHero*,COpinionSet& o,const CTCOpinionSource*)const{o.filled=true;}
    EOpinionReactionType GetAttitudeOrReactionType(const CThing&,bool,const bool*,const CTCOpinionSource*)const;
};
#define FABLE_TEST_OPINION_SELECTION_MODEL
#include "00701010.cpp"

static unsigned state=1234;
static unsigned gen(){state=1664525u*state+1013904223u;return state>>12;}
static void exercise(unsigned trial){
    Definition def;COpinionReactionManager mgr; CThingAICreature thing;
    CTCCreatureOpinionOfHero opinions;CTCOpinionSource source;CTCWife wife;CTCEnemy enemy;
    CReactionFrequencyTraits normal[N],high[N];CReactionMatch matches[2*N];bool filter[N];
    const bool attitudes=(trial&1)!=0,hasSource=(trial&2)!=0,mask=(trial&4)!=0;
    thing.ai=(trial&8)!=0;expectedAI=thing.ai?&thing:0;
    thing.enemy=gen()%6?&enemy:0;enemy.ally=gen()%2!=0;wife.court=gen()%2!=0;thing.wife=gen()%4?&wife:0;
    thing.opinion=gen()%12?&opinions:0;source.restrict.p=gen()%4?0:&faction;source.reversed=gen()%2!=0;
    source.nonstop=gen()%2!=0;mgr.PDef=&def;mgr.FurtherReactionsBlocked=gen()%8==0;
    mgr.ReactionReenableFrame=98+gen()%5;opinions.last=96+gen()%6;
    opinions.forced=gen()%5?OPINION_ATTITUDE_TYPE_LAST:OPINION_ATTITUDE_TYPE_AWE;
    mgr.attitude=(EOpinionAttitudeType)(1+gen()%17);
    const float scores[]={-.5f,0,.005f,.01f,.0101f,.5f,1,2};
    for(unsigned i=0;i<N;++i){
        filter[i]=gen()%3!=0; opinions.enabled[i]=gen()%3!=0;source.enabled[i]=gen()%3!=0;
        mgr.PreReactionDelaySeconds[i]=gen()%5;
        mgr.AttitudeCondition[i]=gen()%3?OPINION_ATTITUDE_TYPE_LAST:(EOpinionAttitudeType)(1+gen()%17);
        normal[i].scale=(gen()%4)*.5f; high[i].scale=(gen()%4)*1.5f;
        def.FrequencyTraits[i]=gen()%2?normal+i:0;def.FrequencyTraitsHigh[i]=gen()%2?high+i:0;
        for(unsigned j=0;j<2;++j){
            CReactionMatch& m=matches[2*i+j];m.ReactionType=i;m.score=scores[gen()%8];def.Matches.push_back(&m);
        }
    }
    unsigned expected=0;
    const bool permitted=!hasSource||!source.restrict.p||(thing.enemy&&(enemy.ally!=source.reversed));
    if(permitted&&thing.opinion&&(attitudes||(!mgr.FurtherReactionsBlocked&&mgr.ReactionReenableFrame<=100))){
        if(attitudes&&!hasSource&&opinions.forced!=OPINION_ATTITUDE_TYPE_LAST) expected=opinions.forced;
        else {
            float best=0;bool found=false;
            for(unsigned k=attitudes?0:18;k<(attitudes?18:N);++k){
                if(!opinions.enabled[k]||(mask&&!filter[k])||100-opinions.last<mgr.PreReactionDelaySeconds[k])continue;
                if(!attitudes&&((hasSource&&!source.enabled[k])||(mgr.AttitudeCondition[k]!=OPINION_ATTITUDE_TYPE_LAST&&mgr.AttitudeCondition[k]!=mgr.attitude)))continue;
                if((k==11||k==12)&&(!thing.wife||!wife.court))continue;
                float a=matches[2*k].score,b=matches[2*k+1].score;
                float score=attitudes&&a==0?b:(a>b?a:b);
                if(!attitudes&&score<0)score=0;
                CReactionFrequencyTraits* weight=(hasSource&&!attitudes&&source.nonstop)?def.FrequencyTraitsHigh[k]:def.FrequencyTraits[k];
                if(weight)score*=weight->scale;
                if((attitudes||score>.01f)&&(!found||score>best)){best=score;found=true;expected=k;}
            }
        }
    }
    unsigned got=mgr.GetAttitudeOrReactionType(thing,attitudes,mask?filter:0,hasSource?&source:0);
    if(got!=expected){printf("trial %u expected %u got %u\n",trial,expected,got);exit(1);}
}
}
int main(){for(unsigned i=0;i<4096;++i)Fixture::exercise(i);puts("4096 model-only cases\n00701010_TEST PASS");return 0;}

#else
#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <stddef.h>
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_OPINION_SELECTION_PASS30
#include "engine/EOpinionReactionType.h"
#include "engine/EOpinionAttitudeType.h"

enum { Count=OPINION_REACTION_TYPE_LAST };
class CCharString {
public:
    long id;
    CCharString(long value):id(value){}
    ~CCharString();
};

#ifndef FABLE_TEST_WITH_OPINION_OWNERS
inline CCharString::~CCharString() {}
#endif

class CDefStringTable {public:char bytes[64];CCharString GetString(long) const;};
CDefStringTable GDefStringTable;

#ifndef FABLE_TEST_WITH_OPINION_OWNERS
inline CCharString CDefStringTable::GetString(long id) const {assert(id==17);return CCharString(id);}
#endif

class NameId { public:long id;NameId(long x):id(x){} NameId(const NameId& n):id(n.id){} };
class Restriction {
public:
    virtual void unused0(){} virtual void unused1(){abort();}
    virtual void unused2(){} virtual void unused3(){} virtual void unused4(){}
    virtual void unused5(){} virtual void unused6(){} virtual void unused7(){}
    virtual void unused8(){} virtual void unused9(){}
    virtual NameId GetName()const {return NameId(17);}
    long refs;
};
class CFaction {public:char bytes[64];};
static CFaction village;
class CFactionManager {public: CFaction* GetPFaction(const CCharString&) const;};
CFaction* CFactionManager::GetPFaction(const CCharString& id)const {
#ifdef FABLE_TEST_WITH_OPINION_OWNERS
    assert(id.id && !strcmp(*reinterpret_cast<const char**>(id.id),"Village"));
#else
    assert(id.id==17);
#endif
return &village;}
class CTCEnemy {public:bool ally;char env[63]; bool IsAlliedWithFaction(const CFaction*)const;};

#ifndef FABLE_TEST_WITH_OPINION_OWNERS
inline bool CTCEnemy::IsAlliedWithFaction(const CFaction* f)const {assert(f==&village);return ally;}
#endif

class CTCWife {public:bool court;char env[63];bool IsCourtableAndNotBlockingIt() const;};

#ifndef FABLE_TEST_WITH_OPINION_OWNERS
inline bool CTCWife::IsCourtableAndNotBlockingIt()const{return court;}
#endif

class CTCCreatureOpinionOfHero {
public:
    char beforeLast[12]; long last;char beforeAttitudes[0x24-0x10];bool* attitudes;
    char beforeReactions[8];bool* reactions;char beforeForced[0x33c-0x34]; EOpinionAttitudeType forced;
};
struct ComponentPair { long key; void* component; };
class CThing {
public:
    char beforeType[0x10];unsigned char type;char beforeMask[0x17];unsigned masks[7];
    ComponentPair *begin,*end,*capacity;
};
class CThingAICreature : public CThing {};
class CThingPlayerCreature:public CThing {};
class CPlayer {public:char bytes[96];CThingPlayerCreature* GetPControlledCreature()const;};
static CPlayer player;static CThingPlayerCreature playerCreature;

#ifndef FABLE_TEST_WITH_OPINION_OWNERS
inline CThingPlayerCreature* CPlayer::GetPControlledCreature()const{return &playerCreature;}
#endif

class CWorld {
public:char pad[0x54];CFactionManager* factions;
    static long __fastcall GetFrame();const CPlayer* PeekMyPlayer() const;
};

#ifndef FABLE_TEST_WITH_OPINION_OWNERS
inline long __fastcall CWorld::GetFrame(){return 100;}
#endif


#ifndef FABLE_TEST_WITH_OPINION_OWNERS
inline const CPlayer* CWorld::PeekMyPlayer()const{return &player;}
#endif

class CMainGameComponent {
protected:static CMainGameComponent* PMainGameComponent;
public:char pad[0x24];CWorld* world;
};
static CMainGameComponent game; CMainGameComponent* CMainGameComponent::PMainGameComponent=&game;
class CTCOpinionSource {
public:char beforeRestriction[0x20];Restriction* restrict;bool reversed, enabled[Count];char pad[3];bool nonstop;void* data,*info;
};
class COpinionSet {public:void *first,*last,*end;COpinionSet();};

#ifndef FABLE_TEST_WITH_OPINION_OWNERS
inline COpinionSet::COpinionSet():first(0),last(0),end(0) {}
#endif

static CThingAICreature* expectedCreature;
static unsigned acquired,matched,weighted,allowed;
class Match {
public:virtual void unused(){} virtual float score(const COpinionSet& set){
#ifdef FABLE_TEST_WITH_OPINION_OWNERS
assert(static_cast<float*>(set.last)-static_cast<float*>(set.first)==5);
for(unsigned i=0;i<5;++i)assert(static_cast<float*>(set.first)[i]==float(i+1)/8);
#else
assert(set.last==thisSet);
#endif
++matched;return value;}
    long type;float value;static void* thisSet;
};
void* Match::thisSet=&matched;
class Weight {
public:virtual float weight(const CThingAICreature* ai){assert(ai==expectedCreature);++weighted;return scale;}
float scale;
};
struct MatchNode {MatchNode* next,*previous;Match* entry;};
struct Definition {char beforeMatches[0xa8];MatchNode* matches;char beforeWeights[0x324-0xac];Weight **normal,**high;};
class COpinionReactionManager {
    friend struct Test;
private:
    EOpinionReactionType GetAttitudeOrReactionType(const CThing&,bool,const bool*,const CTCOpinionSource*)const;
    void GetOpinions(const CTCCreatureOpinionOfHero*,COpinionSet&,const CTCOpinionSource*)const;
public:
    EOpinionAttitudeType GetThingAttitudeToPlayer(const CThing&)const;
    Definition* def;void* world;bool scratch[Count];char pad[5];
    EOpinionAttitudeType conditions[Count];long targeting[Count];unsigned delays[Count];
    char beforeBlocked[0x54c-0x410]; bool blocked;char pad2[3];unsigned reenable;
    bool recursiveMask[Count];
};
static EOpinionAttitudeType playerAttitude;

#ifndef FABLE_TEST_WITH_OPINION_OWNERS
inline void COpinionReactionManager::GetOpinions(const CTCCreatureOpinionOfHero* c,COpinionSet& s,const CTCOpinionSource*)const {
    assert(c&&s.first==0);s.last=Match::thisSet;++acquired;
}
#endif


#ifndef FABLE_TEST_WITH_OPINION_OWNERS
inline EOpinionAttitudeType COpinionReactionManager::GetThingAttitudeToPlayer(const CThing&)const {return playerAttitude;}
#endif


struct Test {
    COpinionReactionManager manager;
    Definition def;CThingAICreature actor;CTCCreatureOpinionOfHero opinion;CTCOpinionSource source;
    Restriction restriction;CTCEnemy enemy;CTCWife wife;ComponentPair components[4];
    MatchNode nodes[8];Match matches[7];Weight normal[Count],high[Count];Weight *wn[Count],*wh[Count];
    bool enable[Count],filter[Count],hasOpinion,hasEnemy,hasWife;unsigned number;
    void setup(unsigned seed) {
        memset(&manager,0,sizeof manager);memset(&actor,0,sizeof actor);memset(&source,0,sizeof source);
        actor.type=seed%2;expectedCreature=actor.type?&actor:0;hasOpinion=seed%13!=0;hasEnemy=seed%7!=0;hasWife=seed%3!=0;
        actor.masks[0]=(hasOpinion?0x8000u:0)|(hasEnemy?0x200u:0);actor.masks[4]=hasWife?0x800000u:0;
        components[0].key=73;components[0].component=&enemy;components[1].key=79;components[1].component=&opinion;
        components[2].key=215;components[2].component=&wife;components[3].key=0;components[3].component=0;
        actor.begin=components;actor.end=components+3;actor.capacity=actor.end;
        opinion.last=96+seed%5;opinion.forced=(seed%9==0)?(EOpinionAttitudeType)(1+seed%17):OPINION_ATTITUDE_TYPE_LAST;
        opinion.attitudes=opinion.reactions=enable;enemy.ally=seed%4>0;wife.court=seed%5>1;
        restriction.refs=2;source.restrict=seed%4==0?&restriction:0;source.reversed=seed%7<4;source.nonstop=seed%5<2;
        manager.def=&def;manager.blocked=seed%17==0;manager.reenable=seed%19==0?101:99;
        def.matches=nodes;def.normal=wn;def.high=wh;number=seed%9<7?7:0;
        playerAttitude=(EOpinionAttitudeType)(1+seed%17);unsigned state=seed*37+901;
        for(unsigned k=0;k<Count;++k) {
            state=state*1664525u+1013904223u;
            enable[k]=state%4!=0;filter[k]=(state>>4)%5!=0;source.enabled[k]=(state>>8)%4!=0;
            manager.recursiveMask[k]=(state>>12)%6!=0;manager.delays[k]=(state>>20)%4;
            manager.conditions[k]=(state>>18)%3?OPINION_ATTITUDE_TYPE_LAST:(EOpinionAttitudeType)(1+k%17);
            normal[k].scale=float((state>>10)%4)*.5f;high[k].scale=float((state>>14)%4);
            wn[k]=(state&1)?normal+k:0;wh[k]=(state&2)?high+k:0;
        }
        for(unsigned j=0;j<=number;++j) {
            nodes[j].next=nodes+(j==number?0:j+1);nodes[j].previous=nodes+(j==0?number:j-1);
            if(j==0)continue;Match& m=matches[j-1];nodes[j].entry=&m;
            const int keys[]={11,12,17,18,54,78,18};
            const float vals[]={-.5f,0,.005f,.01f,.0101f,.5f,2.f};
            m.type=keys[j-1];m.value=vals[(seed+j*3)%7];
        }
    }
    unsigned expected(bool attitudes,const bool* mask,bool sourcePresent) const {
        if(sourcePresent&&source.restrict&&(!hasEnemy||enemy.ally==source.reversed))return 0;
        if(!hasOpinion||(!attitudes&&(manager.blocked||manager.reenable>100)))return 0;
        if(attitudes&&!sourcePresent&&opinion.forced!=OPINION_ATTITUDE_TYPE_LAST)return opinion.forced;
        unsigned attitude=attitudes?0:(sourcePresent?expected(true,manager.recursiveMask,true):playerAttitude);
        bool found=false;float best=0;unsigned result=0;
        for(unsigned k=attitudes?0:18;k<(attitudes?18:Count);++k) {
            if(!enable[k]||(mask&&!mask[k])||100-opinion.last<(long)manager.delays[k])continue;
            if(!attitudes&&sourcePresent&&!source.enabled[k])continue;
            if(!attitudes&&manager.conditions[k]!=OPINION_ATTITUDE_TYPE_LAST&&manager.conditions[k]!=attitude)continue;
            if((k==11||k==12)&&(!hasWife||!wife.court))continue;
            float score=0;
            for(unsigned n=0;n<number;++n)if(matches[n].type==k){
                float candidate=matches[n].value;
                if(candidate>score||(score==0&&attitudes))score=candidate;
            }
            const Weight* trait=!attitudes&&sourcePresent&&source.nonstop?wh[k]:wn[k];
            if(trait)score*=trait->scale;
            if((attitudes||score>.01f)&&(!found||score>best)){found=true;best=score;result=k;}
        }
        return result;
    }
#ifndef FABLE_TEST_WITH_OPINION_OWNERS
    void checkSet(){COpinionSet set;manager.GetOpinions(&opinion,set,0);assert(set.last==Match::thisSet);}
#endif
    static unsigned production(COpinionReactionManager& manager,const CThing& actor,bool mode,const bool* mask,const CTCOpinionSource* source){return manager.GetAttitudeOrReactionType(actor,mode,mask,source);}
    void run(unsigned seed) {
        setup(seed);for(unsigned mode=0;mode<8;++mode){
            bool attitudes=(mode&1)!=0,sourcePresent=(mode&2)!=0;const bool* mask=(mode&4)?filter:0;
            unsigned want=expected(attitudes,mask,sourcePresent);
            unsigned got=manager.GetAttitudeOrReactionType(actor,attitudes,mask,sourcePresent?&source:0);
            if(want!=got){printf("seed %u mode %u expected %u got %u\n",seed,mode,want,got);exit(1);}
            assert(restriction.refs==2); if(got)++allowed;
        }
    }
};
#ifdef FABLE_TEST_WITH_OPINION_OWNERS
template<class T> static T& view(void* p,unsigned n){return *reinterpret_cast<T*>(static_cast<char*>(p)+n);}
static char textPool[64]="";
int main(){
    CFactionManager factions;CWorld world;world.factions=&factions;game.world=&world;
    unsigned char playerManager[128]={0};CPlayer* players[]={&player};view<void*>(&world,0x0c)=playerManager;
    view<CPlayer**>(playerManager,0xc)=players;view<CPlayer**>(playerManager,0x10)=players+1;view<CPlayer**>(playerManager,0x14)=players+1;
    view<char*>(&GDefStringTable,0x14)=textPool;view<char*>(&GDefStringTable,0x18)=textPool+64;strcpy(textPool+21,"Village");
    assert(CWorld::GetFrame()==100&&world.PeekMyPlayer()==&player&&player.GetPControlledCreature()==0);
    CCharString name=GDefStringTable.GetString(17);assert(factions.GetPFaction(name)==&village);
    CTCEnemy noFaction;memset(&noFaction,0,sizeof noFaction);assert(!noFaction.IsAlliedWithFaction(&village));
    CTCWife blockedWife;memset(&blockedWife,0,sizeof blockedWife);view<bool>(&blockedWife,0x15)=true;assert(!blockedWife.IsCourtableAndNotBlockingIt());
    static Test t;COpinionSet inputSet;
    for(long j=0;j<5;++j)static_cast<float*>(inputSet.first)[j]=(float)(j+1)/8;
    for(unsigned i=0;i<1024;++i){
        t.setup(i);t.manager.world=&world;t.hasEnemy=true;t.hasOpinion=true;t.hasWife=true;
        t.actor.masks[0]=0x8200u;t.actor.masks[4]=0x800000u;
        view<void*>(&t.enemy,0x18)=0;view<bool>(&t.wife,0x15)=true;
        t.source.restrict=0;t.source.reversed=false;view<bool>(&t.source,0x1b)=true;t.source.data=&inputSet;
        t.opinion.forced=(EOpinionAttitudeType)(1+i%17);
        assert(t.manager.GetThingAttitudeToPlayer(t.actor)==t.opinion.forced);
        assert(Test::production(t.manager,t.actor,true,0,0)==t.opinion.forced);
        t.manager.blocked=true;assert(Test::production(t.manager,t.actor,false,0,&t.source)==0);
        t.manager.blocked=false;t.manager.reenable=0;t.opinion.last=70;
        for(unsigned k=0;k<Count;++k){t.manager.conditions[k]=OPINION_ATTITUDE_TYPE_LAST;t.manager.delays[k]=0;t.enable[k]=true;t.source.enabled[k]=true;}
        memset(t.wn,0,sizeof t.wn);memset(t.wh,0,sizeof t.wh);t.def.matches=t.nodes;t.nodes[0].next=t.nodes+1;t.nodes[1].next=t.nodes;
        t.nodes[1].entry=t.matches;t.matches[0].type=54;t.matches[0].value=(i&1)?0.5f:0.0f;
        assert(Test::production(t.manager,t.actor,false,0,&t.source)==((i&1)?54u:0u));
        t.source.restrict=&t.restriction;t.source.reversed=false;
        assert(Test::production(t.manager,t.actor,false,0,&t.source)==0&&t.restriction.refs==2);
    }
    assert(matched==1024);free(inputSet.first);printf("5120 owner-linked opinion selection cases, %u actual matches\n00701010_TEST PASS\n",matched);return 0;
}

#else
int main(){
    CDefStringTable table; CCharString n=table.GetString(17);assert(n.id==17);
    CWorld sanityWorld; CTCWife sanityWife;sanityWife.court=true;
    CTCEnemy sanityEnemy;sanityEnemy.ally=true;
    assert(sanityWife.IsCourtableAndNotBlockingIt()&&sanityEnemy.IsAlliedWithFaction(&village));
    assert(CWorld::GetFrame()==100&&sanityWorld.PeekMyPlayer()->GetPControlledCreature()==&playerCreature);
    COpinionReactionManager sanityManager; CThing sanityThing;assert(sanityManager.GetThingAttitudeToPlayer(sanityThing)==playerAttitude);
    assert(offsetof(CTCOpinionSource,nonstop)==0x77&&offsetof(COpinionReactionManager,conditions)==0x5c);
    assert(offsetof(COpinionReactionManager,blocked)==0x54c&&offsetof(CTCCreatureOpinionOfHero,forced)==0x33c);
    CFactionManager factions;CWorld world;world.factions=&factions;game.world=&world;static Test test;test.checkSet();acquired=0;
    for(unsigned i=0;i<1024;++i)test.run(i);
    assert(acquired&&matched&&weighted&&allowed);
    printf("8192 linked opinion cases, %u assessments, %u matches, %u weights, %u choices\n00701010_TEST PASS\n",acquired,matched,weighted,allowed);
    return 0;
}

#endif
#endif
