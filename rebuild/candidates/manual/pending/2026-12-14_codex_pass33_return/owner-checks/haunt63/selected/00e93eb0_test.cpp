#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <new>
#ifdef FABLE_TEST_HAUNTED_OWNERS
#define FABLE_RETAIL_STLP_LIST
#endif
#include "engine/EScriptAIPriority.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CV_HAUNTEDHOUSE_DECLS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_HauntedHouseScript.h"
#ifdef FABLE_TEST_HAUNTED_OWNERS
struct BindingProbe;
#define protected protected: friend struct BindingProbe; protected
#endif
#include "engine/CEntityScriptBinding.h"
#ifdef FABLE_TEST_HAUNTED_OWNERS
#undef protected
#endif
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/TRetVoid.h"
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
#endif

typedef NScript::CV_HauntedHouseScript Quest;
#ifndef FABLE_TEST_HAUNTED_CTOR
inline NScript::CV_HauntedHouseScript::CV_HauntedHouseScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>(data, game) {}
#endif
typedef CEntityScriptBinding<Quest> Binding;
typedef CSpawnedFunc<Quest> Spawn;
typedef std::vector<CScriptThing> Things;
#ifdef FABLE_TEST_HAUNTED_OWNERS
template<> Binding::CEntityScriptBinding(const CCharString&, Quest*, TAllocFunc, unsigned long);
template<> CScriptThing& Things::operator[](unsigned int);
typedef std::list<CCountedPointer<CSpawnedFuncBase> > Threads;
static Threads* tasks;
#endif
C3DVector CScriptThing::NullCoord;
namespace {
struct Game {void** table;};
void* slots[534];
Game game={slots};
unsigned char thread[64];
Quest* quest;
int strings,frames,checks,stopAt,done,enter,door,death,candles,load,early,live,tests;
int created,removed,locked,hidden,off,on,filled,posts,spawned,bindings,localPosts;
const char* text(const CCharString& t){return *reinterpret_cast<const char* const*>(&t);}
struct Actor: CScriptThing {
    int id;
    CCPPointerInfo info;
    bool alive;
    C3DVector position;
    Actor():info(1,0,0){info.Data=this;}
    virtual bool IsAlive() const {return alive;}
    virtual const C3DVector& GetPos() const {assert(id==1);return position;}
};
Actor* actors;
void point(CScriptThing& t,int n){
    assert(!t.PImp.Info && n>0 && n<32);
    t.PImp.Info=&actors[n].info;t.PImp.Data=&actors[n];++t.PImp.Info->RefCount;
}
int id(const CScriptThing& t){assert(t.PImp.Data);return static_cast<Actor*>(t.PImp.Data)->id;}
}
inline CScriptThing::CScriptThing(){}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseClassNonCopyable::CBaseClassNonCopyable(){}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
inline CScriptBase::CScriptBase(){}
inline CScriptBase::~CScriptBase(){}
inline void CScriptBase::Init(){abort();}
inline void CScriptBase::Main(){abort();}
inline void CScriptBase::RegisterMain(){abort();}
inline void CScriptBase::OnPersist(CPersistContext&){abort();}
inline void Quest::RegisterMain(){++live;}
inline void Quest::Init(){++live;}
inline void Quest::OnPersist(CPersistContext&){++live;}
inline void Quest::CheckRegionLeaving(){abort();}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::CCharString(const CCharString& x):PStringData(x.PStringData){++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CScriptThing::CScriptThing(const CScriptThing& x):CBaseClass(x),PImp(x.PImp){}
#endif
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating(){assert(this==quest && ++checks<128);return checks==stopAt;}
#endif
inline CASuspendableProcess::CASuspendableProcess(bool,long,float){}
inline CASuspendableProcess::~CASuspendableProcess(){}
inline void CASuspendableProcess::SuspendableProcess(){abort();}
inline CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool b,long l,float f):CASuspendableProcess(b,l,f){}
inline CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread(){}
inline void CSuspendableProcessMicrothread::RunSuspendableProcess(){abort();}
inline bool CSuspendableProcessMicrothread::SuspendSuspendableProcess(){abort();}
inline void CSuspendableProcessMicrothread::Restart(){abort();}
inline CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& n,unsigned long i)
    :CSuspendableProcessMicrothread(false,0,0),ID(i),Name(n),AssociatedRegionName(""){}
inline void CSpawnedFuncBase::OnPredicateFail(){abort();}
inline void CSpawnedFuncBase::OnInterrupted(){abort();}
template<> inline CCountedPointer<CActiveEntityScriptBase> Binding::CreateActiveEntityScript(const CScriptThing&, FableNScriptUInt64){abort();}
#define ENTITY_ALLOC(name) inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Quest::name::Alloc(Quest&,CScriptDataBase*,const CScriptThing&){abort();}
ENTITY_ALLOC(CM_UndeadHere)
ENTITY_ALLOC(CHHUndead)
ENTITY_ALLOC(CM_QuestControl)
ENTITY_ALLOC(CM_HeroInsideHouse)
#undef ENTITY_ALLOC
inline void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* ptr){
    static const char* names[]={"M_UndeadHere","HHUndead","M_QuestControl","M_HeroInsideHouse"};
    Binding::TAllocFunc callbacks[]={&Quest::CM_UndeadHere::Alloc,&Quest::CHHUndead::Alloc,&Quest::CM_QuestControl::Alloc,&Quest::CM_HeroInsideHouse::Alloc};
    Binding* b=static_cast<Binding*>(ptr);
    assert(this==quest && bindings<4 && !localPosts && b->PParentScript==quest && b->Flags==0 && b->ClassAllocValid);
    assert(!strcmp(text(b->GetEntityScriptName()),names[bindings]) && b->ClassAllocFunc==callbacks[bindings]);
    ++bindings;delete b;
}
inline void CScriptBase::PostAddScriptedEntities(){assert(this==quest && bindings==4 && !localPosts++);}
#ifdef FABLE_TEST_HAUNTED_OWNERS
struct BindingProbe {
    static void retain(Binding* b=0, const CScriptThing* t=0) {if(b)b->Binding::CreateActiveEntityScript(*t,0);}
};
inline const CCharString& CCharString::operator=(const CCharString& x){PStringData=x.PStringData;return *this;}
static void checkTasks(){
    Threads::iterator i=tasks->begin();
    if(i==tasks->end()){assert(!spawned);return;}
    Spawn* s=static_cast<Spawn*>((*i).Get());
    assert(posts==1 && !*text(s->AssociatedRegionName) && !strcmp(text(s->Name),"CheckRegionLeaving"));
    assert(!s->ID && s->PClass==quest && s->Func==&Quest::CheckRegionLeaving);
    assert((*i).GetReferenceCount()==1 && ++i==tasks->end());
    spawned=1;
}
#else
inline void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* ptr,const CCharString& name){
    Spawn* s=static_cast<Spawn*>(ptr);
    assert(this==quest && posts==1 && !spawned++ && !*text(name) && !strcmp(text(s->Name),"CheckRegionLeaving"));
    assert(!s->ID && s->PClass==quest && s->Func==&Quest::CheckRegionLeaving);delete s;
}
#endif
namespace {
void FABLE_FASTCALL step(Game* g,void*){
    assert(g==&game && ++frames<22);
    if(frames>=enter)quest->InHouse=true;
    if(frames>=door)quest->CellarDoorOpen=true;
    if(frames==3 && created && death){
        actors[8+created-2].alive=false;
        if(death==2)actors[8+created-1].alive=false;
    }
}
bool FABLE_FASTCALL completed(Game* g,void*,const CCharString& name){
    assert(g==&game && !strcmp(text(name),"Q_TraderEscort"));return frames>=done;
}
bool FABLE_FASTCALL loaded(Game* g,void*,const CCharString& name){
    assert(g==&game && !strcmp(text(name),"HauntedHouse"));return frames>=load && (!early || frames!=2);
}
CScriptThing* FABLE_FASTCALL find(Game* g,void*,CScriptThing* out,const CCharString& name){
    assert(g==&game);new(out) CScriptThing;
    if(!strcmp(text(name),"PreBarrierHere")){if(live)point(*out,1);}
    else if(!strcmp(text(name),"HH_CellarDoor"))point(*out,2);
    else{assert(!strcmp(text(name),"DoorToLock"));point(*out,3);}
    return out;
}
CScriptThing* FABLE_FASTCALL effect(Game* g,void*,CScriptThing* out,const CCharString& name,const C3DVector& position,const CCharString& empty,float size,bool a,bool b){
    assert(g==&game && !size && !a && !b && !*text(empty));
    assert(!strcmp(text(name),created%2?"NEW_RED_FORCEFIELD_IDLE_SMALL_02":"NEW_RED_FORCEFIELD_IDLE_SMALL_01"));
    assert(!live || &position==&actors[1].position);
    new(out) CScriptThing;point(*out,8+created++);return out;
}
void FABLE_FASTCALL usable(Game* g,void*,const CScriptThing& t,bool yes){assert(g==&game && id(t)==2 && !yes);++locked;}
void FABLE_FASTCALL draw(Game* g,void*,const CScriptThing& t,bool yes){assert(g==&game && id(t)==3 && !yes);++hidden;}
long FABLE_FASTCALL fill(Game* g,void*,const CCharString& key,Things& list){
    assert(g==&game && !strcmp(text(key),"CandleToLight"));++filled;list.clear();
    for (int i=0;i<candles;++i){CScriptThing item;point(item,4+i);list.push_back(item);
#ifndef FABLE_TEST_HAUNTED_OWNERS
        assert(&list[i]==list.begin()+i);
#endif
    }
    return candles;
}
void FABLE_FASTCALL lights(Game* g,void*,const CScriptThing& t,bool yes){
    assert(g==&game && candles && id(t)==4+(yes?on:off)%candles);
#ifdef FABLE_TEST_HAUNTED_OWNERS
    if(yes)checkTasks();
#endif
    if(yes){assert(quest->InHouse && spawned);++on;}else ++off;
}
void FABLE_FASTCALL removeThing(Game* g,void*,const CScriptThing& t,bool a,bool b){
    assert(g==&game && !a && b && id(t)==8+created-2+removed && removed<2);++removed;
}
void FABLE_FASTCALL post(Game* g,void*){assert(g==&game && localPosts==1 && !posts++);}
int one(int cancel){
    ++tests;
    frames=checks=created=removed=locked=hidden=off=on=filled=posts=spawned=bindings=localPosts=0;
    for(int j=1;j<32;++j)actors[j].alive=true;
    stopAt=cancel;
    quest->InHouse=enter==0;quest->CellarDoorOpen=door==0;
#ifdef FABLE_TEST_HAUNTED_OWNERS
    tasks=new(&quest->Threads) Threads;
#endif
    quest->Main();
#ifdef FABLE_TEST_HAUNTED_OWNERS
    checkTasks();
    tasks->~Threads();
#endif
    assert(!strings);
    for(int k=1;k<32;++k)assert(actors[k].info.RefCount==1);
    if(cancel){assert(checks==cancel);return checks;}
    assert(quest->InHouse && quest->CellarDoorOpen && spawned==1 && posts && localPosts && bindings==4);
    assert(locked==hidden && created%2==0 && (!done || done<load || created>=2));
    assert(removed==((created && actors[8+created-1].alive && actors[8+created-2].alive)?2:0));
    assert(on==(filled?candles:0) && off==candles*(filled+(filled!=0)));
    return checks;
}
template<class T> void require(T p){assert(p!=0);}
}
int main(){
    slots[7]=(void*)step;slots[12]=(void*)loaded;slots[64]=(void*)post;slots[72]=(void*)find;
    slots[75]=(void*)fill;slots[100]=(void*)effect;slots[108]=(void*)removeThing;slots[286]=(void*)completed;
    slots[447]=(void*)usable;slots[511]=(void*)draw;slots[533]=(void*)lights;
    require(&CScriptBase::IsActiveThreadTerminating);require(&CScriptBase::AddEntityScriptBinding);
    require(&CScriptBase::PostAddScriptedEntities);require(&CScriptBase::AddSpawnedFunction);
#ifdef FABLE_TEST_HAUNTED_OWNERS
    BindingProbe::retain();
    { CCharString a("region"), b(""); b=a; assert(text(b)==text(a)); }
#endif
    CScriptBase base;
    Actor all[32];actors=all;for(int j=0;j<32;++j)actors[j].id=j;
    Quest object(0,*reinterpret_cast<CGameScriptInterfaceBase*>(&game));quest=&object;
    *reinterpret_cast<void**>(reinterpret_cast<char*>(quest)+0x2c)=thread;
    quest->Quest::Init();quest->Quest::RegisterMain();quest->Quest::OnPersist(*reinterpret_cast<CPersistContext*>(thread));
    assert(live==3);
    {Binding b("",quest,&Quest::CM_UndeadHere::Alloc,0);Spawn f("",0,quest,&Quest::CheckRegionLeaving);}
    for(done=0;done<=5;done+=5)for(load=1;load<=7;load+=3)for(enter=0;enter<=10;enter+=5)
    for(door=0;door<=12;door+=12)for(death=0;death<=2;++death)for(candles=0;candles<5;++candles)
    for(early=0;early<=1;++early)for(live=0;live<=1;++live){
        int n=one(0);for(int i=1;i<=n;++i)one(i);
    }
    printf("00e93eb0_TEST PASS %d barrier, binding, candle and cancellation cases\n",tests);return 0;
}
