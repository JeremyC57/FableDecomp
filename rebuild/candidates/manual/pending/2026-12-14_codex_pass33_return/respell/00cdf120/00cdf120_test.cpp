#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
struct GhostProbe;
#define private private: friend struct GhostProbe; private
#define protected protected: friend struct GhostProbe; protected
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISGHOST

#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_AwakeningTheOracleScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#include "engine/CIsThingAlive.h"
#undef private
#undef protected
#include "engine/fable_script_text.h"
#include "engine/fable_script_distance.h"
// Reuse the real factory-result cleanup emitted by the optimized subject.
template<> CCountedPointer<CEntityScriptBase>::~CCountedPointer();
namespace {
bool actorAlive=true,actorAsleep;
unsigned aliveCalls,asleepCalls,cloneTests;
void CheckPredicate(const NScript::CPredicateBase& source)
{
    NScript::CPredicateBase* copy=source.Clone();
    assert(copy && copy!=&source);
    for (int state=0; state<4; ++state) {
        actorAlive=(state&1)!=0;
        actorAsleep=(state&2)!=0;
        aliveCalls=asleepCalls=0;
        bool result=(*copy)();
        assert(result==(actorAlive));
        assert(aliveCalls==1 && asleepCalls==0);
        ++cloneTests;
    }
    actorAlive=true;
    actorAsleep=false;
    delete copy;
}
}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif
// Unused script slots are supplied only in the isolated test.
#ifndef FABLE_TEST_WITH_SCRIPT_SLOTS
void CScriptThing::DecrementScriptCounter() { abort(); }
bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
float CScriptThing::GetAngleXY() const { abort(); }
CCharString CScriptThing::GetCurrentMapName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
#endif
CCharString CScriptThing::GetDefName() const { abort(); }
C3DVector CScriptThing::GetFocalPos() const { abort(); }
CCharString CScriptThing::GetHomeMapName() const { abort(); }
C3DVector CScriptThing::GetHomePos() const { abort(); }
const CCharString& CScriptThing::GetName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
CThing* CScriptThing::GetPThing() const { abort(); }
#endif
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
long CScriptThing::GetScriptCounter() { abort(); }
void CScriptThing::IncrementScriptCounter() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsAwareOfHero() const { abort(); }
#endif
bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsDead() const { abort(); }
#endif
bool CScriptThing::IsNull() const { abort(); }
bool CScriptThing::IsOpenDoor() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsSneaking() const { abort(); }
#endif
bool CScriptThing::IsSummonedCreature() const { abort(); }
bool CScriptThing::IsUnconscious() const { abort(); }
bool CScriptThing::IsUsable() const { abort(); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
#endif
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgIsKicked() const { abort(); }
#endif
bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
bool CScriptThing::MsgOpenedChest() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
#endif
bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedFlourish() const { abort(); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
#endif
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
void CScriptThing::SetAsUsable(bool) { abort(); }
#endif
void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
#endif
void CScriptThing::UpdateThingAttachment() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }
#endif
bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
#endif

typedef NScript::CQ_AwakeningTheOracleScript Quest;
typedef Quest::CNecropolisGhost Ghost;
typedef std::vector<CScriptThing> Spots;

// The constructor emits the entity table. Unexpected calls are test failures.
void CEntityScriptBase::Init() { abort(); }
void CEntityScriptBase::OnInterrupted() { abort(); }
void CEntityScriptBase::OnPredicateFail() { abort(); }
void CEntityScriptBase::OnPersist(CPersistContext&) { abort(); }
void Ghost::Init() { abort(); }
CScriptBase* Ghost::GetParentScript() const { abort(); }
void Ghost::OnPersist(CPersistContext&) { abort(); }

CGameScriptInterfaceBase* pDSTGame;
namespace {
union ParentImage { double align; unsigned char bytes[sizeof(Quest)]; } parentImage;
union GhostImage { double align; unsigned char bytes[sizeof(Ghost)]; } ghostImage;
Quest* parent=reinterpret_cast<Quest*>(parentImage.bytes);
Ghost* ghost=reinterpret_cast<Ghost*>(ghostImage.bytes);
void* slots[656];
struct Game {void** table;} game={slots};
struct Marker {void** table;} marker;
void* markerMethods[79];
C3DVector position;
int ticks,stopAt,frame,delay,sex,number,active,strings,registered,terminated,reset[2],until[2];
int count,freeIndex,lookups,assigned,readCount,renamed,effects,lines,conversations,people;
int predicates,removes,facing,teleports,checks;
bool nearHero;
char decimal[16],dialogue[90];
CScriptThing* me;
CScriptThing* hero;
const char* text(const CCharString& s) {return *reinterpret_cast<const char* const*>(&s);}
}
#define FABLE_TEST_WITH_SCRIPT_PORTS
struct GhostProbe {
    // ODR-use the exact non-dispatching entry points for the isolated test link.
    static void bind(Ghost& entity, CPersistContext& context, unsigned slot) {
        switch (slot) {
        case 0: entity.CEntityScriptBase::~CEntityScriptBase(); break;
        case 1: entity.CEntityScriptBase::Init(); break;
        case 2: entity.CEntityScriptBase::OnPredicateFail(); break;
        case 3: entity.CEntityScriptBase::OnInterrupted(); break;
        case 4: entity.CEntityScriptBase::OnPersist(context); break;
        case 5: entity.Ghost::Init(); break;
        case 6: entity.Ghost::GetParentScript(); break;
        case 7: entity.Ghost::OnPersist(context); break;
        }
    }
    static void run() {ghost->Ghost::Main();}
    static void checkFactory(const CScriptThing& target) {
        memcpy(parentImage.bytes+0x40, &pDSTGame, sizeof(pDSTGame));
        for (int index=0;index<128;++index) {
            CCountedPointer<CEntityScriptBase> entity=Ghost::Alloc(*parent,0,target);
            Ghost* created=static_cast<Ghost*>(entity.Data);
            assert(created && &created->ParentClass==parent && !created->PMasterData);
            assert(entity.Info && entity.Info->RefCount==1);
        }
    }
    static void point(CScriptThing* target) {target->PImp.Data=reinterpret_cast<CScriptThing*>(&marker);}
    static long grave() {return ghost->MyGraveNumber;}
    static bool predicate(const NScript::CPredicateBase& p) {return p();}
};
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
#endif
bool CScriptThing::IsAlive() const { ++aliveCalls; return actorAlive; }
const C3DVector& CScriptThing::GetPos() const {assert(this==me);return position;}
CCharString::CCharString(const char* name,long length):PStringData(0) {
    assert(name && length==-1); ++strings; *reinterpret_cast<const char**>(this)=name;
}
CCharString::CCharString(const CCharString& other):PStringData(0) {
    *reinterpret_cast<const char**>(this)=text(other); ++strings;
}
CCharString::~CCharString() {assert(--strings>=0);}
bool CCharString::operator!=(const char* s) const {return strcmp(text(*this),s)!=0;}
CCharString CScriptThing::GetDataString() const {
    assert(!PImp.IsNull() && count>0);
    ++readCount;
    return CCharString(assigned==freeIndex?"Available":"SpotTaken");
}
CCharString FABLE_FASTCALL GFIntToCharString(long n) {
    assert(n==number);sprintf(decimal,"%ld",n);return CCharString(decimal);
}
CCharString FABLE_FASTCALL operator+(const char* prefix,const CCharString& suffix) {
    assert(!strcmp(prefix,sex==1?"TEXT_QST_B03_GHOST_MALE_NEAR_GRAVE":"TEXT_QST_B03_GHOST_NEAR_GRAVE"));
    assert(!strcmp(text(suffix),decimal));sprintf(dialogue,"%s%s",prefix,text(suffix));return CCharString(dialogue);
}
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& one,const CScriptThing& two,float d) {
    assert(&one==me && &two==hero && d==15);return nearHero;
}
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& p) {
    assert(this==ghost && !predicates++ && GhostProbe::predicate(p));
    CheckPredicate(p);
}
#ifndef FABLE_TEST_WITH_GHOST_THREAD
bool CEntityScriptBase::IsActiveThreadTerminating() const {
    assert(this==ghost && ++ticks<512);
    return removes || facing || ticks==stopAt;
}
#else
namespace {
unsigned char process[64];
void* entityMethods[7];
CScriptBase* FABLE_FASTCALL getParent(Ghost* entity,void*) {
    assert(entity==ghost && ++ticks<512);
    process[5]=(removes || facing || ticks==stopAt);
    return parent;
}
}
#endif
namespace {
void FABLE_FASTCALL step(Game* g,void*) {assert(g==&game && ++frame<=delay+2);}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*) {assert(g==&game);return hero;}
CScriptThing* FABLE_FASTCALL nearest(Game* g,void*,CScriptThing* out,const CScriptThing&,const CCharString& key) {
    assert(g==&game && !strcmp(text(key),"GhostPos")); ++lookups;
    assigned=active ? (lookups-2<count?lookups-2:count-1) : 0;
    if(active && freeIndex>=0 && assigned>freeIndex) assigned=freeIndex;
    new(out) CScriptThing; GhostProbe::point(out);return out;
}
void FABLE_FASTCALL mark(Marker* m,void*,const CCharString& value) {
    assert(m==&marker && !strcmp(text(value),"SpotTaken") && ++renamed<=2);
}
void FABLE_FASTCALL moveTo(Game* g,void*,const CScriptThing& actor,const CScriptThing&,bool b) {
    assert(g==&game && &actor==me && !b && ++teleports<=2);
}
void FABLE_FASTCALL turn(Game* g,void*,const CScriptThing& actor,const CScriptThing&,bool b) {
    assert(g==&game && &actor==me && !b && !facing++ && teleports==2);
}
void FABLE_FASTCALL dismiss(Game* g,void*,const CScriptThing& actor,bool a,bool b) {
    assert(g==&game && &actor==me && !a && b && !removes++ && teleports==1);
}
long FABLE_FASTCALL allocateTimer(Game* g,void*) {
    assert(g==&game && active<2); ++registered; until[active]=0; return active++;
}
void FABLE_FASTCALL releaseTimer(Game* g,void*,long n) {
    assert(g==&game && --active==n);++terminated;
}
void FABLE_FASTCALL setTimer(Game* g,void*,long n,long amount) {
    assert(g==&game && n>=0 && n<active && amount==(n==0?8:16));until[n]=frame+amount;++reset[n];
}
long FABLE_FASTCALL getTimer(Game* g,void*,long n) {
    assert(g==&game && n>=0 && n<active);return until[n]>frame?until[n]-frame:0;
}
bool FABLE_FASTCALL enabled(Game* g,void*,const CScriptThing&) {
    assert(g==&game && active==2); return frame<=delay;
}
CScriptThing* FABLE_FASTCALL flash(Game* g,void*,CScriptThing* out,const CCharString& name,const C3DVector& p,const CCharString& empty,float n,bool a,bool b) {
    assert(g==&game && !strcmp(text(name),"Ghost_Appear_01") && &p==&position && !*text(empty) && !n && !a && !b);
    ++effects;return new(out) CScriptThing;
}
long FABLE_FASTCALL begin(Game* g,void*,const CScriptThing& actor,bool a,bool b) {
    assert(g==&game && &actor==me && !a && !b);return ++conversations;
}
void FABLE_FASTCALL participant(Game* g,void*,long id,const CScriptThing& who) {
    assert(g==&game && id==conversations && &who==hero);++people;
}
int FABLE_FASTCALL gender(Game* g,void*,const CScriptThing& who) {assert(g==&game && &who==me);return sex;}
void FABLE_FASTCALL say(Game* g,void*,long id,const CCharString& speech,bool b,const CScriptThing& one,const CScriptThing& two) {
    assert(g==&game && id==people && !strcmp(text(speech),dialogue) && !b && &one==me && &two==hero);++lines;
}
int one(int stop) {
    parent->PositionTaken=0;parent->GraveNumbersGivenOut=number-1;
    stopAt=stop;ticks=frame=registered=terminated=reset[0]=reset[1]=0;
    lookups=readCount=renamed=effects=lines=conversations=people=predicates=removes=facing=teleports=0;
    GhostProbe::run();
    assert(!strings && !active && registered==terminated && predicates==1);
    if(!stop) {
        assert(renamed==1+(freeIndex>=0) && teleports==renamed && facing==(freeIndex>=0?1:0) && removes==!facing);
        assert(GhostProbe::grave()==number+facing && parent->PositionTaken==(count>0?1:0));
        assert(lines==(nearHero && number<13?(delay+15)/16:0) && lines==people && lines==conversations);
        assert(reset[0]==(delay+7)/8 && reset[1]==lines && effects==1+reset[0]+lines);
        assert(frame==delay+2 && registered==2);
        assert(readCount==(count==0?0:1+(freeIndex<0?count:freeIndex+1)));
    } else assert(ticks==stop);
    ++checks;
    return ticks;
}
}
template<class T> static void require(T ptr) {assert(ptr!=0);}
int main() {
    {CCharString test("probe");}
    require(&GhostProbe::bind);
    require(&CEntityScriptBase::Init);
    require(&CEntityScriptBase::OnInterrupted);
    require(&CEntityScriptBase::OnPredicateFail);
    require(&CEntityScriptBase::OnPersist);
    require(&CEntityScriptBase::SetPredicate);require(&CEntityScriptBase::IsActiveThreadTerminating);
    require(&GFIntToCharString);require(&IsDistanceBetweenThingsUnder);
    require(static_cast<CCharString(FABLE_FASTCALL *)(const char*,const CCharString&)>(&operator+));
    require(static_cast<bool(CCharString::*)(const char*) const>(&CCharString::operator!=));
    slots[7]=(void*)step;slots[70]=(void*)getHero;slots[77]=(void*)nearest;
    slots[87]=(void*)allocateTimer;slots[88]=(void*)releaseTimer;slots[89]=(void*)setTimer;slots[90]=(void*)getTimer;
    slots[100]=(void*)flash;slots[108]=(void*)dismiss;slots[364]=(void*)begin;slots[365]=(void*)participant;
    slots[366]=(void*)say;slots[472]=(void*)moveTo;slots[475]=(void*)turn;slots[513]=(void*)gender;slots[576]=(void*)enabled;
    marker.table=markerMethods;markerMethods[4]=(void*)mark;
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<Game**>(ghostImage.bytes+4)=&game;
    *reinterpret_cast<Quest**>(ghostImage.bytes+20)=parent;
#ifdef FABLE_TEST_WITH_GHOST_THREAD
    *reinterpret_cast<void***>(ghostImage.bytes)=entityMethods;
    *reinterpret_cast<void**>(parentImage.bytes+0x2c)=process;
    entityMethods[3]=(void*)getParent;
#endif
    me=new(ghostImage.bytes+8) CScriptThing;
    CScriptThing target;hero=&target;
    GhostProbe::checkFactory(target);
    const int delays[]={0,1,8,9,17};
    for(count=0;count<4;++count) {
        Spots* points=new(&parent->DiggingPoints) Spots(count,target);
        for(freeIndex=-1;freeIndex<count;++freeIndex)
        for(int k=0;k<5;++k) for(sex=0;sex<2;++sex)
        for(number=11;number<=13;++number) for(int close=0;close<=1;++close) {
            nearHero=close!=0;delay=delays[k];
            int total=one(0);
            for(int n=1;n<total;++n) one(n);
        }
        points->~Spots();
    }
    me->~CScriptThing();
    printf("00cdf120_TEST PASS %d grave, timer and interruption paths\n",checks);
    assert(cloneTests);
    printf("predicate clone contexts %u\n",cloneTests);
    return 0;
}
