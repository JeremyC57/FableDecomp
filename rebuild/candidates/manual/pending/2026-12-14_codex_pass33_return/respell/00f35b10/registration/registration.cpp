#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#ifdef FABLE_TEST_REAL_QUEUE
#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
#endif
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_MINION_LEAD_GUARD_PASS33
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
#include "engine/CIsThingAlive.h"
#include "engine/CRGBColour.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CQ_MinionClifftopChaseScript.h"
#undef FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29

#undef private
#undef protected
#include "engine/CSpawnedFunc1.h"
typedef NScript::CQ_MinionClifftopChaseScript Parent;
typedef Parent::CGuardToLeadTheWay Entity;

static int destroyed;
CEntityScriptBase::~CEntityScriptBase() {++destroyed;}
#ifndef FABLE_TEST_REAL_QUEUE
void CEntityScriptBase::Init(){abort();}
void CEntityScriptBase::OnInterrupted(){abort();}
void CEntityScriptBase::OnPredicateFail(){abort();}
void CEntityScriptBase::OnPersist(CPersistContext&){abort();}
void Entity::Init(){abort();}
CScriptBase* Entity::GetParentScript() const {return &ParentClass;}
#endif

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
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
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
static Parent* parent=reinterpret_cast<Parent*>(parentStorage.data);
static Entity* object;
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
#ifndef FABLE_TEST_REAL_QUEUE
inline CScriptThing::CScriptThing(const CScriptThing& x):CBaseClass(x),PImp(x.PImp){}
#endif
inline const C3DVector& CScriptThing::GetPos() const{abort();}
inline CSpawnedFuncBase::~CSpawnedFuncBase(){if(this!=parent->PActiveThread)++released;}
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
    assert(!ID && registrations<1);
    if(registrations==0)assert(!strcmp(text(n),"ParentClass.GuardChatter"));
    ++registrations;StopRunning=false;
}
inline void CSpawnedFuncBase::OnPredicateFail(){abort();}
inline void CSpawnedFuncBase::OnInterrupted(){abort();}
inline void Parent::GuardChatter(CScriptThing x){
    assert(this==parent && callbacks++==0 && x.PImp.Data==actor);
}


typedef NScript::CIsThingAlive Alive;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
static int mode,cancel,polls,frames,finds,pauses,targets,heals,attempts,lines,followed,removed,cleared,mission;
static bool begun,attached,hit,finished;
static CScriptThing *hero,*enemy;
static CCPPointerInfo* info;
static int reads;
struct Actor : CScriptThing {
    virtual bool IsAlive() const {
        ++reads;
        if((mode&2) && reads==2)return false;
        return reads<=3;
    }
};
#ifndef FABLE_TEST_REAL_QUEUE
bool Alive::operator()()const {abort();}
#endif
inline Alive::CIsThingAlive(const CScriptThing& argument):Thing(argument){}
inline Alive::~CIsThingAlive(){}
NScript::CPredicateBase* Alive::Clone()const{
    assert(Thing.PImp.Data==actor && !begun);
    begun=true;
    return new Alive(Thing);
}
inline bool CEntityScriptBase::IsActiveThreadTerminating() const{
    assert(this==object && ++polls<64);return polls==cancel;
}
inline CBaseObject::CBaseObject():IntelligentPointer(0){}
inline CBaseObject::~CBaseObject(){}
inline void CBaseObject::Validate()const{abort();}
inline void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
inline bool Handle::IsPerformingScriptTask()const{abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
inline bool Handle::IsValid()const{return (mode&4)!=0;}
inline void Handle::Release(){++cleared;}
inline bool CScriptThing::MsgIsHitBy(const CCharString& k)const{
    assert(this==me && !*text(k));hit=(mode&8)!=0;return hit;
}
inline CCharString CScriptThing::GetDataString()const{assert(this==me);return CCharString("GUARD");}
inline CCharString FABLE_FASTCALL operator+(const char* x,const CCharString& y){
    assert(!strcmp(x,"TEXT_QST_045_") && !strcmp(text(y),"GUARD"));return CCharString("TEXT_QST_045_GUARD");
}
inline CCharString FABLE_FASTCALL operator+(const CCharString& x,const char* y){
    assert(!strcmp(text(x),"TEXT_QST_045_GUARD") && !strcmp(y,"_HINT_10"));return CCharString("TEXT_QST_045_GUARD_HINT_10");
}
static void FABLE_FASTCALL stepGame(void* p,void*){
    assert(p==&game && begun && ++frames<64);
    if(registrations && ++mission==2){
        parent->MissionSucceeded=(mode&64)!=0;
        parent->MissionFailed=!parent->MissionSucceeded;
    }
}
static CScriptThing* FABLE_FASTCALL getHero(void* p,void*){assert(p==&game);return hero;}
static CCharString* FABLE_FASTCALL active(void* p,void*,CCharString* out){
    assert(p==&game);return new(out) CCharString("Minions");
}
static void FABLE_FASTCALL attach(void* p,void*,const CScriptThing& t,const CCharString& title){
    assert(p==&game && &t==me && !strcmp(text(title),"Minions"));attached=true;
}
static CScriptThing* FABLE_FASTCALL nearest(void* p,void*,CScriptThing* out,const CScriptThing& t,const CCharString& name){
    assert(p==&game && attached && &t==hero && !strcmp(text(name),"MinionAttackingGuard"));
    new(out) CScriptThing;
    if(++finds>(mode&1)){out->PImp.Data=enemy;out->PImp.Info=info;++info->RefCount;}
    return out;
}
static void FABLE_FASTCALL pauseGame(void* p,void*,float sec){assert(p==&game && sec==0.5f);++pauses;}
static void FABLE_FASTCALL target(void* p,void*,const CScriptThing& t,const CScriptThing& who){
    assert(p==&game && (&t==me)==(!targets) && (&who==me)==(targets!=0));
    assert((targets?t:who).PImp.Data==enemy);++targets;
}
static void FABLE_FASTCALL heal(void* p,void*,const CScriptThing& t,float n,bool b){
    assert(p==&game && &t==me && n==100 && !b && hit);++heals;
}
static bool FABLE_FASTCALL start(void* p,void*,const CScriptThing& t,Handle&,int priority){
    assert(p==&game && &t==me && priority==3);return ++attempts>((mode&16)?1:0);
}
static long FABLE_FASTCALL talk(void* p,void*,const CScriptThing& t,bool a,bool b){assert(p==&game && &t==me && !a && !b);return 776;}
static void FABLE_FASTCALL invite(void* p,void*,long id,const CScriptThing& t){assert(p==&game && id==776 && &t==hero);}
static void FABLE_FASTCALL hint(void* p,void*,long id,const CCharString& label,bool b,const CScriptThing& t,const CScriptThing& empty){
    assert(p==&game && id==776 && !strcmp(text(label),"TEXT_QST_045_GUARD_HINT_10") && !b && &t==me && !empty.PImp.Data);
    ++lines;
}
static void FABLE_FASTCALL follow(void* p,void*,const CScriptThing& t,const CScriptThing& h,float n,bool b){
    assert(p==&game && &t==me && &h==hero && n==3 && b && !followed++);
}
static void FABLE_FASTCALL region(void* p,void*,const CScriptThing& h,const CScriptThing& t,bool b){
    assert(p==&game && &t==me && &h==hero && b && followed++==1);
}
static void FABLE_FASTCALL show(void* p,void*,bool b){assert(p==&game && b && followed++==2);}
static long FABLE_FASTCALL addBar(void* p,void*,const CScriptThing& t,const CRGBColour& col,const CCharString& key,float scale){
    assert(p==&game && &t==me && col.R==0 && col.G==255 && col.B==0 && col.A==255);
    assert(!strcmp(text(key),"HUD_QUEST_ICON_GUARD") && scale==1 && followed++==3);
    return 321;
}
static void FABLE_FASTCALL removeGuard(void* p,void*,const CScriptThing& t,bool a,bool b){
    assert(p==&game && &t==me && !a && b && registrations==1);++removed;
}
inline void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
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

#ifdef FABLE_TEST_REAL_QUEUE
static int markers;
static void FABLE_FASTCALL marker(void* p,void*,const CScriptThing& t,const CCharString& n){
    assert(p==&game && &t==me && !strcmp(text(n),"HUD_ORB_GREEN_SMALL"));
    ++markers;
}
#endif
struct InitProbe {
    static void setup(CEntityScriptBase* created){
        object=static_cast<Entity*>(created);
        assert(object && object->GetParentScript()==parent && &object->ParentClass==parent && !object->PMasterData);
        assert(&object->Game==reinterpret_cast<CGameScriptInterfaceBase*>(&game));
        me=&object->Me;
        assert(me->PImp.Data==actor);
    }
    static void init(){
        object->Entity::Main();
    }
    static void check(){if(registrations)assert(object->HealthBarID==321);

    }
};
int main(){
    { CSpawnedFuncBase probe("Probe",0); }
    CCharString (FABLE_FASTCALL *op)(const CCharString&,const CCharString&)=operator+;
    retain(op);
    retain(&Parent::GuardChatter);

    retain(&CScriptBase::AddSpawnedFunction);
    { CCharString a("a"), b(""); b=a; assert(text(b)==text(a)); }
    CScriptThing source;
    CCPPointerInfo info(1,0,&source);
    for(int j=0;j<900;++j)slots[j]=(void*)ignore;


    slots[7]=(void*)stepGame;slots[8]=(void*)start;slots[70]=(void*)getHero;slots[77]=(void*)nearest;
    slots[108]=(void*)removeGuard;slots[229]=(void*)follow;slots[265]=(void*)heal;slots[321]=(void*)show;
    slots[325]=(void*)addBar;slots[364]=(void*)talk;slots[365]=(void*)invite;slots[366]=(void*)hint;
    slots[376]=(void*)pauseGame;slots[451]=(void*)target;slots[465]=(void*)attach;slots[480]=(void*)region;
    slots[655]=(void*)active;
    retain(&CEntityScriptBase::SetPredicate);retain(&CEntityScriptBase::IsActiveThreadTerminating);
    retain(&Handle::IsValid);retain(&Handle::Release);
    CCharString (FABLE_FASTCALL *l)(const char*,const CCharString&)=operator+;
    CCharString (FABLE_FASTCALL *r)(const CCharString&,const char*)=operator+;
    retain(l);retain(r);
    {Handle sample; }
    Actor attacker;
    hero=&source;enemy=&attacker;::info=&info;
    int cases=0;
    for(mode=0;mode<128;++mode){
      int maximum=0;
      for(cancel=0;cancel<=maximum;++cancel){
        ++cases;
        polls=frames=finds=pauses=targets=heals=attempts=lines=followed=removed=cleared=mission=reads=0;
        begun=attached=hit=false;
        parent->PointedToPrisonPath=(mode&32)!=0;
        parent->MissionFailed=parent->MissionSucceeded=false;

        registrations=callbacks=step=released=0;
        tasks=new(&parent->Threads) Threads;
        *reinterpret_cast<void**>(parentStorage.data+0x40)=&game;
        actor=mode&1 ? &source:0;
        CCountedPointer<CEntityScriptBase> created;
        {
            CScriptThing start;
            if(actor){start.PImp.Data=actor;start.PImp.Info=&info;++info.RefCount;}
            created=Entity::Alloc(*parent,0,start);
        }
        assert(created.GetReferenceCount()==1 && destroyed==cases-1);
        InitProbe::setup(created.Get());
#ifdef FABLE_TEST_REAL_QUEUE
        slots[350]=(void*)marker;
        created.Get()->Init();
        assert(markers==cases && !strings);
#endif
        {
            CSpawnedFuncBase thread("Probe",0);
            parent->PActiveThread=&thread;
            InitProbe::init();InitProbe::check();
            const NScript::CPredicateBase* condition=thread.PPredicate.Get();
            assert(condition && thread.PPredicate.GetReferenceCount()==1);
            assert(static_cast<const Alive*>(condition)->Thing.PImp.Data==actor);
        }
        parent->PActiveThread=0;

        assert(begun);
        if(!cancel){
            maximum=polls;
            assert(removed==1 && followed==4 && parent->PointedToPrisonPath && lines==((mode&32)?0:1));
            assert(finds==1+(mode&1) && pauses==(mode&1) && targets==((mode&2)?0:2));
            assert(heals==((mode&8) && !(mode&2) ? 1:0));
            assert(attempts==((mode&16)?2:1) && cleared==((mode&4)?2:1) && mission==2);
        }else assert(polls==cancel && !removed);
        if(!registrations){
            assert(cancel && !strings);
            tasks->~Threads();created.reset(0);assert(destroyed==cases);assert(info.RefCount==1);
            continue;
        }


        assert(registrations==1 && strings==2*1);
        int k=0;
        for(Threads::iterator it=tasks->begin();it!=tasks->end();++it,++k){
            assert(k<1 && (*it).GetReferenceCount()==1);
            Task* t=static_cast<Task*>((*it).Get());
            assert(!t->ID && t->PClass==parent && t->Par1.PImp.Data==actor);
            assert(!*text(t->AssociatedRegionName) && !strcmp(text(t->Name),labels[k]));
            assert(!t->StopRunning);
            t->Task::SuspendableProcess();
            assert(t->StopRunning && callbacks==k+1);
        }
        assert(k==1 && info.RefCount==(actor ? 2+1:1));
        tasks->~Threads();
        created.reset(0);assert(destroyed==cases);
        assert(released==1 && !strings && info.RefCount==1);
    }
    }
    printf("00da7d30_TEST PASS %d guard combat, mission and cancellation paths\n",cases);
    return 0;
}
