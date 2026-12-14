#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_JOSS_HERO_ENTITY_PASS33
// Flags: /O2 /Oy /W3
// Leaf: ?Main@Cjoss_test_scriptsScript@NScript@@UAEXXZ
// Inline-budget: the original assignment expands for fire_heart and jim. Five other
// assignments call 008AB980. Default stock flags and five depth-zero statement
// regions keep these calls and the independent temporary destructors in their retail form.
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_JOSS_HIT_MESSAGE_WRAPPERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#ifdef FABLE_TEST_WITH_REAL_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#endif
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/Cjoss_test_scriptsData.h"
#include "engine/Cjoss_test_scriptsScript.h"
#define FABLE_RETAIL_CENTITYSCRIPTBINDING_CTOR_DECL_PASS33
#include "engine/CEntityScriptBinding.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"
#include "stlport/fable_containers.h"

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
inline bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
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
#endif

inline void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector&, float, EScriptEntityMoveType, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { abort(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
inline CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, const char*, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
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

typedef NScript::Cjoss_test_scriptsScript Quest;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef std::vector<CScriptThing> Actors;
C3DVector CScriptThing::NullCoord;
namespace {
union Script {double align;unsigned char data[sizeof(Quest)];} image;
Quest* quest=reinterpret_cast<Quest*>(image.data);
struct Game{void** table;};
void* slots[550];
Game game={slots};
unsigned char thread[64];
int strings,things,objects,frames,checks,cancel,cases;
int limit,miss,delay,number,attempts,busy,quests,started,onscreen,hits,arrows,heroMoves,success;
int throwsDone,combos,exhausted,groups,targets,requested[8],taskChecks;
const char* text(const CCharString& s){return *reinterpret_cast<const char* const*>(&s);}
struct Character : CScriptThing {
    int id;
    CCPPointerInfo count;
    Character():count(1,0,0){count.Data=this;}
    virtual bool IsAlive() const {return true;}
    virtual bool MsgIsHitByWithFlourish(const CCharString& k) const{
        assert(id==3 && !strcmp(text(k),"SCRIPT_NAME_HERO"));++hits;return (frames&1)!=0;
    }
    virtual bool MsgIsHitByWithProjectileWeapon(const CCharString& k,float& p) const{
        assert(id==3 && !strcmp(text(k),"SCRIPT_NAME_HERO") && !p);p=3.5f;++arrows;return (frames&2)!=0;
    }
};
Character* actors;
CScriptThing* hero;
Handle* role;
void point(CScriptThing& t,int n){
    assert(!t.PImp.Info && n>0 && n<13);
    t.PImp.Data=&actors[n];t.PImp.Info=&actors[n].count;++t.PImp.Info->RefCount;
}
int id(const CScriptThing& t){assert(t.PImp.Data);return static_cast<Character*>(t.PImp.Data)->id;}
}
inline CBaseClass::CBaseClass(){++things;}
inline CBaseClass::~CBaseClass(){assert(--things>=0);}
inline CBaseObject::CBaseObject():IntelligentPointer(0){++objects;}
inline CBaseObject::~CBaseObject(){assert(--objects>=0);}
inline void CBaseObject::Validate() const {abort();}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
inline bool CScriptThing::MsgPerformedFlourish() const{assert(this==hero);++heroMoves;return (frames&1)!=0;}
inline bool CScriptThing::MsgPerformedSuccessfulFlourish() const{assert(this==hero);++success;return (frames&2)!=0;}
inline bool Handle::IsValid() const{return role==this;}
inline void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
inline bool Handle::IsPerformingScriptTask() const{assert(this==role);return taskChecks++<busy;}
inline void Handle::SummonerLightningOrbAttackTarget(const CScriptThing& t){assert(this==role && id(t)==1);++throwsDone;}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating(){assert(this==quest && ++checks<256);return cancel?checks==cancel:frames==limit;}
#endif
namespace {
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*){assert(g==&game);return hero;}
void FABLE_FASTCALL step(Game* g,void*){assert(g==&game && ++frames<=limit);thread[5]=frames==limit;}
void FABLE_FASTCALL activate(Game* g,void*,const CCharString& key){
    assert(g==&game && quests<2 && !strcmp(text(key),quests?"bandit_level_cutscene":"guy_script"));++quests;
}
CScriptThing* FABLE_FASTCALL lookup(Game* g,void*,CScriptThing* out,const CCharString& name){
    static const char* names[]={"","fireh","summoner","jim","bob","my_generator","pinky","perky"};
    int n=1;while(n<8 && strcmp(text(name),names[n]))++n;
    assert(g==&game && n<8 && quests==2);new(out) CScriptThing;
    if(++requested[n]>miss)point(*out,n);
    return out;
}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing& t,Handle& h,EScriptAIPriority p){
    assert(g==&game && id(t)==2 && !role && p==SCRIPT_AI_PRIORITY_HIGHEST);
    if(++started<=attempts)return false;role=&h;return true;
}
void FABLE_FASTCALL combo(Game* g,void*,const CScriptThing& t,bool b){assert(g==&game && id(t)==4 && b);++combos;}
bool FABLE_FASTCALL depleted(Game* g,void*,const CScriptThing& t){
    assert(g==&game && id(t)==5);++exhausted;return frames>4;
}
long FABLE_FASTCALL group(Game* g,void*,const CCharString& key,Actors& list){
    assert(g==&game && !strcmp(text(key),"dan_bandit") && list.empty());++groups;
    if(frames<delay || !number)return 0;
    CScriptThing* p=static_cast<CScriptThing*>(malloc(number*sizeof(CScriptThing)));
    for(int i=0;i<number;++i){new(p+i) CScriptThing;point(p[i],9+i);}
    CScriptThing** range=reinterpret_cast<CScriptThing**>(&list);
    range[0]=p;range[1]=range[2]=p+number;
    return number;
}
void FABLE_FASTCALL aim(Game* g,void*,const CScriptThing& t,const CScriptThing& other){
    assert(g==&game && id(t)==9+targets && &other==hero && ++targets<=number);
}
int nonnegative(int n){return n>0?n:0;}
int minimum(int a,int b){return a<b?a:b;}
int one(int stop){
    cancel=stop;frames=checks=quests=started=hits=arrows=heroMoves=success=0;
    throwsDone=combos=exhausted=groups=targets=taskChecks=0;
    memset(requested,0,sizeof requested);thread[5]=limit==0;role=0;
    quest->Quest::Main();
    assert(!strings && !objects && things==14 && quests==2);
    for(int n=1;n<13;++n)assert(actors[n].count.RefCount==(n==8?2u:1u));
    if(!stop){
        assert(frames==limit && heroMoves==limit && success==limit);
        int after=nonnegative(limit-miss-1);
        assert(hits==after && arrows==after && combos==after && exhausted==after);
        for(int j=1;j<=7;++j)assert(requested[j]==minimum(j==2?after:limit,miss+1));
        int ready=nonnegative(limit-2*(miss+1));
        assert(started==minimum(ready,attempts+1) && taskChecks==nonnegative(ready-started));
        assert(throwsDone==nonnegative(taskChecks-busy));
        assert(groups==(number?minimum(delay+1,limit):limit) && targets==(limit>delay?number:0));
    }else assert(checks==stop);
    ++cases;return checks;
}
}
template<class T> static void require(T p){assert(p!=0);}
int main(){
    slots[7]=(void*)step;slots[8]=(void*)start;slots[70]=(void*)getHero;slots[72]=(void*)lookup;
    slots[75]=(void*)group;slots[276]=(void*)activate;slots[451]=(void*)aim;slots[526]=(void*)combo;slots[549]=(void*)depleted;
    *reinterpret_cast<Game**>(image.data+0x40)=&game;*reinterpret_cast<void**>(image.data+0x2c)=thread;
    require(&CScriptBase::IsActiveThreadTerminating);require(&Handle::IsValid);
    {CCharString key("");Actors list;Handle h;}
    Character population[13];actors=population;
    for(int i=0;i<13;++i)population[i].id=i;
    CScriptThing target;hero=&target;point(target,8);
    for(limit=0;limit<=9;++limit)for(miss=0;miss<=2;++miss)for(delay=0;delay<=3;++delay)
    for(number=0;number<4;++number)for(attempts=0;attempts<2;++attempts)for(busy=0;busy<2;++busy){
        int n=one(0);
#ifndef FABLE_TEST_WITH_THREAD_OWNER
        for(int j=1;j<n;++j)one(j);
#endif
    }
    printf("00ef9280_TEST PASS %d activation, lookup, targeting and cancellation cases\n",cases);return 0;
}
