#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_RESTART_MARKER_PASS33
#define FABLE_TEST_FIREHEART_VILLAGER_PASS33
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_FIREHEART_VILLAGER_PASS33
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_FireHeartScript.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_text.h"
#include "engine/fable_script_fade.h"
float FABLE_FASTCALL GetSquaredDistanceBetweenThings(const CScriptThing&, const CScriptThing&);

typedef NScript::CQ_FireHeartScript Quest;
typedef Quest::CFH_Villager Entity;

#include "engine/C3DVector.h"
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
struct Thing { void** table; void* data; void* info; };
static unsigned long *storage, parent[sizeof(Quest)/4];
static Quest* script=reinterpret_cast<Quest*>(parent);
static void* gameSlots[920];
static void* game=gameSlots;
static void* actorSlots[79];
static Thing hero;
static int ready, nearDad, stop, polls, frames, step, strings, ctors, drops;
static int actorRefs, movieRefs, moviePayload, actorPayload;
static Handle* actor;
static void at(bool ok,int line)
{
    if (!ok) { printf("failure %d, step %d, polls %d, stop %d, ready %d near %d\n",line,step,polls,stop,ready,nearDad); exit(1); }
}
#define check(x) at((x),__LINE__)
static bool same(const CCharString& s,const char* text)
{
    return strcmp(*reinterpret_cast<const char* const*>(&s),text)==0;
}
inline CCharString::CCharString(const char* p,long n):PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(p))) {check(n==-1);++strings;}
inline CCharString::~CCharString(){--strings;}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseObject::CBaseObject():IntelligentPointer(0){++ctors;}
inline CBaseObject::~CBaseObject(){++drops;}
inline void CBaseObject::Validate() const {abort();}

inline bool CEntityScriptBase::IsActiveThreadTerminating() const {check((const void*)this==storage && polls<40);return ++polls==stop;}
inline bool Handle::IsValid() const {check(!PImp.Data && !PImp.Info);return false;}
inline void Handle::Release() {abort();}
inline bool CScriptThing::IsAlive()const{abort();}
inline void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
template<class T> struct ServiceTable:T {virtual ~ServiceTable() {}};
template struct ServiceTable<CScriptThing>;
template<> CCountedPointer<CEntityScriptBase>::~CCountedPointer();
#ifndef FABLE_TEST_WITH_MOVIE
inline void CEntityScriptBase::OnPersist(CPersistContext&){abort();}
inline void CEntityScriptBase::Init(){abort();}
inline void CEntityScriptBase::OnInterrupted(){abort();}
inline void CEntityScriptBase::OnPredicateFail(){abort();}
inline CEntityScriptBase::~CEntityScriptBase(){check((void*)this==storage);}
inline CScriptBase* Entity::GetParentScript() const{return &ParentClass;}
template struct ServiceTable<CEntityScriptBase>;
#endif
inline void Entity::Init(){abort();}
template struct ServiceTable<Entity>;
template struct ServiceTable<Handle>;
template<class T> static void require(T addr){check(addr!=0);}
struct BaseCheck : CBaseObject {};

static void install(void* p,void* payload,void (__fastcall* release)(void*))
{
    void** h=static_cast<void**>(p);
    check(!h[2] && !h[3]);
    CCPPointerInfo* count=new CCPPointerInfo(1,release,payload);
    h[2]=payload;h[3]=count;
}

static Thing* __fastcall getHero(void* g,void*){check(g==&game);return &hero;}

static int id, event, talk, option, attempts, turns, moves, tasks, speeches, added, lines, removed, killed, created, performed, asks;
static bool speaking[6],paused;
static Thing* me;
static C3DVector escape;
static char number[4],prefix[80],suffix[80];
inline CCharString::CCharString(const CCharString& s):PStringData(s.PStringData){++strings;}
inline CCharString::operator const char*() const{return reinterpret_cast<const char*>(PStringData);}
inline CCharString FABLE_FASTCALL GFIntToCharString(long i) {
    check(i==id);sprintf(number,"%d",i);return CCharString(number);
}
inline CCharString FABLE_FASTCALL operator+(const char* key,const CCharString& num) {
    check(strcmp(key,"TEXT_QST_B01_VILLAGER")==0 && same(num,number));
    sprintf(prefix,"%s%s",key,number);return CCharString(prefix);
}
inline CCharString FABLE_FASTCALL operator+(const CCharString& key,const char* extra) {
    check(same(key,prefix) && (!strcmp(extra,"_COMMENT_NEW") || !strcmp(extra,"_ON_TALK")));
    sprintf(suffix,"%s%s",prefix,extra);return CCharString(suffix);
}
#ifndef FABLE_TEST_WITH_MOVIE
inline CScriptThing::CScriptThing(){}
inline CScriptThing::CScriptThing(const CScriptThing&){}
#endif
inline CScriptThing Handle::GetScriptThing() const {check(this==actor && paused);return CScriptThing();}
inline bool Handle::IsPerformingScriptTask() const {
    check(this==actor);
    if (paused) {check(speeches==1);return ++tasks<=nearDad;}
    check(moves==1);
    return ++performed>nearDad && performed<=nearDad+2;
}
inline void Handle::MoveToPosition(const C3DVector& point,float speed,EScriptEntityMoveType move,bool a,bool b) {
    check(this==actor && !paused && &point==&escape && speed==1 && move==1 && !a && b && !moves++);
}
inline void Handle::Speak(const CScriptThing& t,const char* key,ETextGroupSelectionMethod method,bool a,bool b,bool c) {
    char expected[80];sprintf(expected,"TEXT_QST_B01_VILLAGER%d_ON_TALK",id);
    check(this==actor && paused && (const void*)&t==&hero && method==2 && !a && b && !c);
    check(!strcmp(key,expected) && !speeches++);
}
static void __fastcall frame(void* g,void*) {
    check(g==&game);++frames;
    if(actor && !paused && !moves) {check(!turns++);if(event!=1 && event!=2)script->MissionSucceeded=true;}
}
static void __fastcall dropActor(void* p){check(p==&actorPayload && !paused && movieRefs==created);++actorRefs;}
static void __fastcall dropMovie(void* p){check(p==&moviePayload && !paused && !actorRefs);++movieRefs;}
static bool __fastcall begin(void* g,void*,Thing* t,Handle* h,int priority) {
    check(g==&game && t==me && priority==4 && !actor);
    if(++attempts<=ready)return false;
    actor=h;install(h,&actorPayload,dropActor);return true;
}
static void __fastcall movie(void* g,void*,const CCharString& name,Movie* h) {
    check(g==&game && same(name,"") && !paused && !created++ && actor && talk);
    install(h,&moviePayload,dropMovie);
}
static void __fastcall pauseAll(void* g,void*,bool pause) {
    check(g==&game && pause!=paused && created && !movieRefs); paused=pause;
}
static float __fastcall health(void* g,void*,Thing* subject) {
    check(g==&game && paused && !subject->data && !subject->info);
    return talk==2?1.0f:0.0f;
}
static void __fastcall removeEntity(void* g,void*,Thing* who,bool a,bool b) {
    check(g==&game && who==me && !a && b && !removed++ && !killed && !paused);
}
static bool __fastcall hit(void* t,void*,const CCharString& key) {
    check(t==me && same(key,"SCRIPT_NAME_HERO"));return event==1;
}
static bool __fastcall ability(void* t,void*,const CCharString& key) {
    check(t==me && same(key,"SCRIPT_NAME_HERO") && event!=1);return event==2 || event==3;
}
static bool __fastcall heal(void* t,void*,int which,const CCharString& key) {
    check(t==me && same(key,"SCRIPT_NAME_HERO") && which==14 && (event==2 || event==3));return event==3;
}
static bool __fastcall talked(void* t,void*,const CCharString& key) {
    check(t==me && same(key,"SCRIPT_NAME_HERO"));++asks;return talk!=0;
}
static const C3DVector* __fastcall position(void* t,void*) {
    check(t==&script->VillagerEscapeMarker);return &escape;
}
static long __fastcall conversation(void* g,void*,Thing* t,bool a,bool b) {
    check(g==&game && t==me && !a && !b && !added++);return 71;
}
static void __fastcall person(void* g,void*,long token,Thing* t){check(g==&game && token==71 && t==&hero);}
static void __fastcall line(void* g,void*,long token,const CCharString& text,bool a,Thing* t,Thing* u){
    char expected[80];sprintf(expected,"TEXT_QST_B01_VILLAGER%d_COMMENT_NEW",id);
    check(g==&game && token==71 && same(text,expected) && !a && t==me && u==&hero && !lines++);
}
inline float FABLE_FASTCALL GetSquaredDistanceBetweenThings(const CScriptThing& t,const CScriptThing& marker) {
    check((const void*)&t==me && &marker==&script->VillagerEscapeMarker && moves && performed==nearDad+3);
    return option?16.0f:16.01f;
}
inline void FABLE_FASTCALL FadeOutAndKillEntity(const CScriptThing& t,float delay,bool a,bool b) {
    check((const void*)&t==me && delay==2.5f && a && b && option && !killed++ && !removed);
}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif
// Unused script slots are supplied only in the isolated test.
#ifndef FABLE_TEST_WITH_SCRIPT_SLOTS
inline void CScriptThing::DecrementScriptCounter() { abort(); }
inline bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
inline float CScriptThing::GetAngleXY() const { abort(); }
inline CCharString CScriptThing::GetCurrentMapName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
#endif
inline CCharString CScriptThing::GetDefName() const { abort(); }
inline C3DVector CScriptThing::GetFocalPos() const { abort(); }
inline CCharString CScriptThing::GetHomeMapName() const { abort(); }
inline C3DVector CScriptThing::GetHomePos() const { abort(); }
inline const CCharString& CScriptThing::GetName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CThing* CScriptThing::GetPThing() const { abort(); }
#endif
inline FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
inline long CScriptThing::GetScriptCounter() { abort(); }
inline void CScriptThing::IncrementScriptCounter() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsAwareOfHero() const { abort(); }
#endif
inline bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsDead() const { abort(); }
#endif
inline bool CScriptThing::IsNull() const { abort(); }
inline bool CScriptThing::IsOpenDoor() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsSneaking() const { abort(); }
#endif
inline bool CScriptThing::IsSummonedCreature() const { abort(); }
inline bool CScriptThing::IsUnconscious() const { abort(); }
inline bool CScriptThing::IsUsable() const { abort(); }
inline bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
inline bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
#endif
inline bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKicked() const { abort(); }
#endif
inline bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
inline bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
inline bool CScriptThing::MsgOpenedChest() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
#endif
inline bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
inline bool CScriptThing::MsgPerformedFlourish() const { abort(); }
inline bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
inline bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
inline bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
inline bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
inline bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
#endif
inline CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
inline void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline void CScriptThing::SetAsUsable(bool) { abort(); }
#endif
inline void CScriptThing::SetDataString(const CCharString&) { abort(); }
inline void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
#endif
inline void CScriptThing::UpdateThingAttachment() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }
#endif
inline bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
inline CCharString CScriptThing::GetDataString() const { abort(); }
inline const C3DVector& CScriptThing::GetPos() const { abort(); }
#endif

inline void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { abort(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing&, const char*, const CCharString&, const CCharString&,
                                 const CCharString&, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing&, const CCharString&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(const CCharString&, bool, bool, bool, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString&, bool, bool, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString&, long, bool, bool, bool, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing&, EScriptEntityMoveType, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() { abort(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Wait(float) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Validate() const { abort(); }


int main()
{
    CScriptThing original;
#ifndef FABLE_TEST_WITH_MOVIE
    {CScriptThing copy(original);}
    require(&Entity::GetParentScript);
#endif
    require(&CEntityScriptBase::IsActiveThreadTerminating);require(&Handle::IsValid);require(&Handle::Release);
    require(&GFIntToCharString);require(&GetSquaredDistanceBetweenThings);require(&FadeOutAndKillEntity);
    {BaseCheck base;CCharString s="";check(same(s,""));
    CCharString v="TEXT_QST_B01_VILLAGER";
    require(static_cast<CCharString (__fastcall *)(const char*,const CCharString&)>(&operator+));
    require(static_cast<CCharString (__fastcall *)(const CCharString&,const char*)>(&operator+));
    check(strlen(v)>0);}
    gameSlots[7]=(void*)frame;gameSlots[8]=(void*)begin;gameSlots[70]=(void*)getHero;
    gameSlots[108]=(void*)removeEntity;gameSlots[264]=(void*)health;
    gameSlots[364]=(void*)conversation;gameSlots[365]=(void*)person;gameSlots[366]=(void*)line;
    gameSlots[370]=(void*)movie;gameSlots[379]=(void*)pauseAll;
    actorSlots[6]=(void*)position;actorSlots[21]=(void*)hit;actorSlots[27]=(void*)talked;
    actorSlots[41]=(void*)heal;actorSlots[42]=(void*)ability;
    int cases=0;
    for (id=2;id<=3;++id) for (event=0;event<6;++event) for(talk=0;talk<=2;++talk)
    for(option=0;option<2;++option) for(ready=0;ready<3;++ready) for(nearDad=0;nearDad<3;++nearDad) {
        int last=0;
        for(stop=0;stop<=last;++stop) {
            {
            memset(parent,0,sizeof(parent));
            parent[16]=reinterpret_cast<unsigned long>(&game);
            CCountedPointer<CEntityScriptBase> subject=Entity::Alloc(*script,0,original);
            check(subject.Data && subject.Info && subject.Info->RefCount==1);
            check(subject.Data->GetParentScript()==script);
            storage=reinterpret_cast<unsigned long*>(subject.Data);
            storage[7]=id;
            me=reinterpret_cast<Thing*>(&storage[2]);
            me->table=actorSlots;
            *reinterpret_cast<void***>(&script->VillagerEscapeMarker)=actorSlots;
            bool** list=reinterpret_cast<bool**>(&script->ShouldVillagerSpeak);
            list[0]=speaking;list[1]=list[2]=speaking+6;
            speaking[id]=option!=0;
            script->HasHeroHitVillagersGroupOne=event==4 && id==2;
            script->HasHeroHitVillagersGroupTwo=event==4 && id==3;
            script->MissionSucceeded=event==5;
            attempts=turns=moves=tasks=speeches=added=lines=removed=killed=created=performed=asks=0;
            polls=frames=step=strings=ctors=drops=actorRefs=movieRefs=0; actor=0;
            subject.Data->Main();
            }
            check(!strings && !paused && drops==ctors && movieRefs==created && actorRefs==int(actor!=0));
            check(added==lines && speaking[id]==bool(option && !added));
            if(stop)check(polls==stop && !killed && !removed);
            else {
                last=polls;
                bool attacked=event==1 || event==2;
                bool ran=event<4;
                check(actorRefs==int(event!=4) && asks==int(ran));
                check(movieRefs==int(ran && talk) && speeches==int(ran && talk==2));
                check(moves==int(attacked) && added==int(ran && option && !attacked));
                check(killed==int(attacked && option) && removed==1-killed);
                check(script->HasHeroHitVillagersGroupOne==((event==4 || attacked) && id==2));
                check(script->HasHeroHitVillagersGroupTwo==((event==4 || attacked) && id==3));
            }
            ++cases;
        }
    }
    printf("00d37530_TEST PASS %d villager, speech, flight and cleanup cases\n",cases);
    return 0;
}
