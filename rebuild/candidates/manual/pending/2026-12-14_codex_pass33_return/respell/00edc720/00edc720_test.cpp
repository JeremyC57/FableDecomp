#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HANGING_TIMER_INLINES_PASS30
#define FABLE_RETAIL_CV_TEMPLEOFLIGHTSCRIPT_ACOLYTEGOOD
#define FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CSpawnedFuncBase.h"
struct InitProbe;
#define private private: friend struct ::InitProbe; private
#define protected protected: friend struct ::InitProbe; protected
#include "engine/CV_TempleOfLightScript.h"
#include "engine/fable_script_def_global.h"
#undef private
#undef protected
#include "engine/CSpawnedFunc1.h"
typedef NScript::CV_TempleOfLightScript Parent;
typedef Parent::CTOL_AcolyteGood Entity;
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

static int strings;
static const char* text(const CCharString& s) {return *reinterpret_cast<const char* const*>(&s);}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::CCharString(const CCharString& other):PStringData(other.PStringData){++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseClassNonCopyable::CBaseClassNonCopyable(){}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable(){}

typedef CSpawnedFunc1<Parent, CScriptThing> Task;
typedef std::list<CCountedPointer<CSpawnedFuncBase> > Threads;
static union { double align; unsigned char data[sizeof(Parent)]; } parentStorage;
static union { double align; unsigned char data[sizeof(Entity)]; } entityStorage;
static Parent* parent=reinterpret_cast<Parent*>(parentStorage.data);
static Entity* object=reinterpret_cast<Entity*>(entityStorage.data);
static Threads* tasks;
static void* slots[900];
static void** game=slots;
static CScriptThing* me;
static CScriptThing* actor;
static int registrations,callbacks,step,released;
static char labels[2][160];
inline CCharString FABLE_FASTCALL operator+(const CCharString& a,const CCharString& b){
    assert(!strcmp(text(a),"ParentClass.") && registrations<2);
    strcpy(labels[registrations],text(a));strcat(labels[registrations],text(b));
    return CCharString(labels[registrations]);
}
inline CScriptThing::CScriptThing(){}
inline const C3DVector& CScriptThing::GetPos() const{abort();}
inline bool CScriptThing::IsAlive() const{abort();}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsDead() const{abort();}
#endif
inline CSpawnedFuncBase::~CSpawnedFuncBase(){++released;}
inline const CCharString& CCharString::operator=(const CCharString& x){PStringData=x.PStringData;return *this;}
#ifndef FABLE_TEST_REAL_QUEUE
inline void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* p,const CCharString& region){
    assert(this==parent && !*text(region));
    p->AssociatedRegionName=region;
    tasks->push_back(CCountedPointer<CSpawnedFuncBase>(p));
}
#endif
static void FABLE_FASTCALL ignore(){abort();}
template<class F> static void retain(F f){assert(f);}
inline CASuspendableProcess::CASuspendableProcess(bool,long,float){}
inline CASuspendableProcess::~CASuspendableProcess(){}
inline void CASuspendableProcess::SuspendableProcess(){abort();}
inline CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool b,long l,float f):CASuspendableProcess(b,l,f){}
inline CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread(){}
inline void CSuspendableProcessMicrothread::RunSuspendableProcess(){abort();}
inline bool CSuspendableProcessMicrothread::SuspendSuspendableProcess(){abort();}
inline void CSuspendableProcessMicrothread::Restart(){abort();}
inline CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& n,unsigned long i)
    :CSuspendableProcessMicrothread(false,0,0),ID(i),Name(n),AssociatedRegionName("") {
    if(!strcmp(text(n),"Probe"))return;
    assert(!ID && registrations<2);
    if(registrations==0)assert(!strcmp(text(n),"ParentClass.WatchForAcolyteHit"));
    if(registrations==1)assert(!strcmp(text(n),"ParentClass.WatchForAcolyteDeath"));
    ++registrations;StopRunning=false;
}
inline void CSpawnedFuncBase::OnPredicateFail(){abort();}
inline void CSpawnedFuncBase::OnInterrupted(){abort();}
inline void Parent::WatchForAcolyteHit(CScriptThing x){
    assert(this==parent && callbacks++==0 && x.PImp.Data==actor);
}
inline void Parent::WatchForAcolyteDeath(CScriptThing x){
    assert(this==parent && callbacks++==1 && x.PImp.Data==actor);
}


CDefPointer<const CScriptDef> pGlobalScriptDef;
CGameScriptInterfaceBase* pDSTGame;
static union {double align;unsigned char bytes[sizeof(CScriptDef)];} def;
static CScriptDef* setting=reinterpret_cast<CScriptDef*>(def.bytes);
static int indexValue, duration;
static void FABLE_FASTCALL setTimer(void* p,void*,long i,long time){
    assert(p==&game && registrations==2 && step++==0);
    assert(i==indexValue && time==duration);
}
static void FABLE_FASTCALL setInfo(void* p,void*,const CScriptThing& t,bool x,bool y,bool z){
    assert(p==&game && step++==1 && &t==me && !x && !y && !z);
}
static void FABLE_FASTCALL pushable(void* p,void*,CScriptThing t,bool x){
    assert(p==&game && step++==2 && t.PImp.Data==actor && !x);
}
struct InitProbe {
    static void setTimerIndex(){object->AcolytePrayerTimer.TimerIndex=indexValue;}
    static void init(){
        object->Entity::Init();
    }
    static void check(){

    }
};
int main(){
    { CSpawnedFuncBase probe("Probe",0); }
    CCharString (FABLE_FASTCALL *op)(const CCharString&,const CCharString&)=operator+;
    retain(op);
    retain(&Parent::WatchForAcolyteHit);
    retain(&Parent::WatchForAcolyteDeath);

    retain(&CScriptBase::AddSpawnedFunction);
    { CCharString a("a"), b(""); b=a; assert(text(b)==text(a)); }
    CScriptThing source;
    CCPPointerInfo info(1,0,&source);
    for(int j=0;j<900;++j)slots[j]=(void*)ignore;

    slots[89]=(void*)setTimer;slots[360]=(void*)setInfo;slots[844]=(void*)pushable;
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<CScriptDef**>(&pGlobalScriptDef)=setting;
    for(int pass=0;pass<32;++pass){
        registrations=callbacks=step=released=0;
        tasks=new(&parent->Threads) Threads;
        memset(entityStorage.data,0xFF,sizeof(Entity));
        *reinterpret_cast<void**>(entityStorage.data+4)=&game;
        *reinterpret_cast<Parent**>(entityStorage.data+0x14)=parent;
        me=new(entityStorage.data+8) CScriptThing;
        actor=pass&1 ? &source:0;
        if(actor){me->PImp.Data=actor;me->PImp.Info=&info;++info.RefCount;}

        indexValue=300+pass;
        duration=pass*37-14;
        setting->TempleAcolytePrayerTimer=duration;
        InitProbe::setTimerIndex();
        parent->AttackedByHero=true;
        InitProbe::init();InitProbe::check();
        assert(step==3);assert(!parent->AttackedByHero);

        assert(registrations==2 && strings==2*2);
        int k=0;
        for(Threads::iterator it=tasks->begin();it!=tasks->end();++it,++k){
            assert(k<2 && (*it).GetReferenceCount()==1);
            Task* t=static_cast<Task*>((*it).Get());
            assert(!t->ID && t->PClass==parent && t->Par1.PImp.Data==actor);
            assert(!*text(t->AssociatedRegionName) && !strcmp(text(t->Name),labels[k]));
            assert(!t->StopRunning);
            t->SuspendableProcess();
            assert(t->StopRunning && callbacks==k+1);
        }
        assert(k==2 && info.RefCount==(actor ? 2+2:1));
        tasks->~Threads();
        me->~CScriptThing();
        assert(released==2 && !strings && info.RefCount==1);
    }
    *reinterpret_cast<CScriptDef**>(&pGlobalScriptDef)=0;
    puts("00edc720_TEST PASS 32 task registration, execution and release paths");
    return 0;
}
