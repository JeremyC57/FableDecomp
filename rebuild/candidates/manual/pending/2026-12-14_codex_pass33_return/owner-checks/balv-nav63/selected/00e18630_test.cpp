#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR


#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CScriptGameResourceObjectMovieBase;
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/C3DVector.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "stlport/fable_map.h"
#include "engine/fable_script_animation_defaults.h"   // NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations 0x01375748
#include "engine/CEntityScriptBinding.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
#define FABLE_RETAIL_CQ_WHITEBALVERINEWWSCRIPT_CKG_CHIEF
#define FABLE_RETAIL_WHITE_BALVERINE_BINDINGS_PASS33
#include "engine/EMusicSetType.h"
#include "engine/CQ_WhiteBalverineWWScript.h"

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
#endif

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

typedef NScript::CQ_WhiteBalverineWWScript Quest;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
typedef std::map<CCharString,Handle> Cast;
C3DVector CScriptThing::NullCoord;
namespace NGlobalConsole {bool GDefaultToUsingPhysicsInCutsceneAnimations;}
namespace {
struct Game{void** table;};
void* slots[700];
Game game={slots};
union Script {double align;unsigned char data[sizeof(Quest)];} image;
Quest* quest=reinterpret_cast<Quest*>(image.data);
unsigned char thread[64];
CScriptThing *boss,*hero,*marker;
Handle *actor,*entry;
int mode,delay,length,valid,reads,frames,checks,cancel,strings,objects,things;
int primary,backup,rounds,spawned,targeted,animated,attacks,randoms,stages,sounds;
int clips,assignments,drops,waiting,paused,camera,scenes,cases,pauses,swaps,initial;
bool vulnerable;
const char* text(const CCharString& key){return *reinterpret_cast<const char* const*>(&key);}
}
#ifndef FABLE_TEST_WHITE_BALVERINE_WITH_SPAWN
CScriptThing::CScriptThing() {}
CScriptThing::~CScriptThing() {}
const C3DVector& CScriptThing::GetPos() const { abort(); }
void Quest::SpawnBalverines() { abort(); }
#endif

void Quest::MonitorBalverine() { abort(); }
inline CBaseClass::CBaseClass(){++things;}
inline CBaseClass::~CBaseClass(){assert(--things>=0);}
inline CBaseObject::CBaseObject():IntelligentPointer(0){++objects;}
inline CBaseObject::~CBaseObject(){assert(--objects>=0);}
inline void CBaseObject::Validate() const {abort();}

typedef CSpawnedFunc<Quest> Job;
typedef CEntityScriptBinding<Quest> Binding;
namespace {
int regions, batch, jobs, posted, objectives, parentPlay;
Job* work[3];
}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CScriptBase::CScriptBase() {}
inline CScriptBase::~CScriptBase() {}
inline void CScriptBase::RegisterMain() {abort();}
inline void CScriptBase::Main() {abort();}
inline void CScriptBase::Init() {abort();}
inline void CScriptBase::OnPersist(CPersistContext&) {abort();}
inline CASuspendableProcess::CASuspendableProcess(bool,long,float){StopRunning=false;}
inline CASuspendableProcess::~CASuspendableProcess(){}
inline void CASuspendableProcess::SuspendableProcess(){abort();}
inline CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool b,long n,float t):CASuspendableProcess(b,n,t){}
inline CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread(){}
inline void CSuspendableProcessMicrothread::RunSuspendableProcess(){abort();}
inline bool CSuspendableProcessMicrothread::SuspendSuspendableProcess(){abort();}
inline void CSuspendableProcessMicrothread::Restart(){abort();}
inline CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& name,unsigned long id):
    CSuspendableProcessMicrothread(false,0,0.f), ID(id), Name(name), AssociatedRegionName(""){}
inline CSpawnedFuncBase::~CSpawnedFuncBase(){}
inline void CSpawnedFuncBase::OnPredicateFail(){abort();}
inline void CSpawnedFuncBase::OnInterrupted(){abort();}
inline CCharString::CCharString(const CCharString& s):PStringData(s.PStringData){++strings;}
inline CWideString::CWideString(const wchar_t*):PStringData(0){++strings;}
inline CWideString::~CWideString(){assert(--strings>=0);}
template<> inline CCountedPointer<CActiveEntityScriptBase> Binding::CreateActiveEntityScript(const CScriptThing&,FableNScriptUInt64){abort();}
template<class T> struct BindingCall : T {
    void call(const CScriptThing& thing) { T::CreateActiveEntityScript(thing,0); }
};
template struct BindingCall<Binding>;
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Quest::CWBWW_WhiteBalverine::Alloc(Quest&,CScriptDataBase*,const CScriptThing&){abort();}
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Quest::CWBWW_SoldierBalverine::Alloc(Quest&,CScriptDataBase*,const CScriptThing&){abort();}
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Quest::CKG_Chief::Alloc(Quest&,CScriptDataBase*,const CScriptThing&){abort();}

inline void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* f,const CCharString& r){
    const char* names[]={"Main","MonitorBalverine","SpawnBalverines"};
    assert(this==quest && jobs<3 && f && !f->ID && !*text(r));
    assert(!strcmp(text(f->Name),names[jobs]));
    Job* j=static_cast<Job*>(f);
    assert(j->PClass==quest && j->Func);
    if(jobs==1)assert(j->Func==&Quest::MonitorBalverine);
    if(jobs==2)assert(j->Func==&Quest::SpawnBalverines);
    work[jobs++]=j;
}
inline void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* e){
    const char* names[]={"KG_Chief","WBWW_WhiteBalverine","WBWW_SoldierBalverine"};
    Binding::TAllocFunc targets[]={&Quest::CKG_Chief::Alloc,&Quest::CWBWW_WhiteBalverine::Alloc,&Quest::CWBWW_SoldierBalverine::Alloc};
    Binding* b=static_cast<Binding*>(e);
    assert(this==quest && batch<3 && b->PParentScript==quest && b->ClassAllocValid && b->Flags==1);
    assert(b->ClassAllocFunc==targets[batch] && !strcmp(names[batch],text(e->GetEntityScriptName())));
    ++batch;
    delete b;
}
inline void CScriptBase::PostAddScriptedEntities(){assert(this==quest && batch==3 && !posted++);}
namespace {
void FABLE_FASTCALL region(Game* g,void*,const CCharString& q,const CCharString& r){
    const char* names[]={"KnotholeGlade","Witchwood4","DemonDoor_KnotholeGlade"};
    assert(g==&game && !strcmp(text(q),"Q_WhiteBalverineWW") && regions<3 && !strcmp(text(r),names[regions++]));
}
void FABLE_FASTCALL post(Game* g,void*){assert(g==&game && posted++==1);}
void FABLE_FASTCALL generators(Game* g,void*,const CCharString& l,bool b){assert(g==&game && !strcmp(text(l),"Witchwood4") && !b);}
bool FABLE_FASTCALL loaded(Game* g,void*,const CCharString& l){assert(g==&game && !strcmp(text(l),"WitchWood_7"));return true;}
void FABLE_FASTCALL persistent(Game* g,void*,const CScriptThing& b,bool on){assert(g==&game && &b==boss && on);}
void FABLE_FASTCALL goal(Game* g,void*,const CCharString& questKey,const CCharString& key,const CCharString& l,const CCharString& r){
    assert(g==&game && !strcmp(text(questKey),"Q_WhiteBalverineKnotholeGlade") && strstr(text(key),"OBJECTIVE_07"));
    assert(!strcmp(text(l),"Witchwood4") && !strcmp(text(r),"KnotholeGlade") && !objectives++);
}
}
inline bool CScriptThing::IsAlive() const {abort();}
inline CCharString::CCharString(const char* key,long length):PStringData(0){
    assert(length==-1);*reinterpret_cast<const char**>(this)=key;++strings;
}
inline CCharString::~CCharString(){assert(--strings>=0);}
#ifdef FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
// Exercise both the counted pointer owner and virtual movie deletion.  A second
// movie inside the payload verifies that the deleting destructor releases PImp.
namespace {
namespace MovieTest {
int sharing, started, singles, shared, directDrops, nestedDrops;
int complete, interrupted;
Movie* payload;
Movie* nested;
CCPPointerInfo* first;
CCPPointerInfo* second;
CCountedPointer<Movie>* other;
void FABLE_FASTCALL dropNested(void* object)
{
    assert(!paused && object == nested && second && second->RefCount == 0);
    assert(!payload && !first && directDrops == nestedDrops + 1);
    CScriptGameResourceObjectBase* base = nested;
    second = 0;
    nested = 0;
    ++nestedDrops;
    delete base;
}
void FABLE_FASTCALL dropPayload(void* object)
{
    assert(!paused && object == payload && first && first->RefCount == 0);
    assert(payload->PImp.Data == nested && payload->PImp.Info == second);
    assert(second && second->RefCount == 1 && directDrops == nestedDrops);
    ++directDrops;
    CScriptGameResourceObjectBase* base = payload;
    first = 0;
    payload = 0;
    delete base;
    assert(!second && !nested && directDrops == nestedDrops);
}
void finish()
{
    assert(!paused);
    if (other) {
        assert(other->Info == first && other->Data == first->Data);
        assert(first && first->RefCount == 1 && started == directDrops + 1);
        delete other;
        other = 0;
    }
    assert(!first && !second && !payload && !nested);
    assert(started == directDrops);
#ifdef FABLE_TEST_WHITE_BALVERINE_WITH_SPAWN
    assert(directDrops == nestedDrops);
#endif
}
#ifndef FABLE_TEST_WHITE_BALVERINE_WITH_SPAWN
void FABLE_FASTCALL dropLocal(void* data)
{
    assert(!paused && data && first && first->Data == data && first->RefCount == 0);
    ++directDrops;
    first = 0;
}
#endif
void begin(Movie& handle)
{
#ifndef FABLE_TEST_WHITE_BALVERINE_WITH_SPAWN
    finish();
    assert(!handle.PImp.Info && !handle.PImp.Data);
    ++started;
    if (sharing) ++shared; else ++singles;
    first = new CCPPointerInfo(1, dropLocal, &handle);
    handle.PImp.Data = &handle;
    handle.PImp.Info = first;
    if (sharing) other = new CCountedPointer<Movie>(handle.PImp);
#else
    finish();
    assert(!handle.PImp.Info && !handle.PImp.Data);
    ++started;
    payload = new Movie;
    nested = new Movie;
    second = new CCPPointerInfo(1, dropNested, nested);
    payload->PImp.Data = nested;
    payload->PImp.Info = second;
    first = new CCPPointerInfo(1, dropPayload, payload);
    handle.PImp.Data = payload;
    handle.PImp.Info = first;
    if (sharing) {
        ++shared;
        other = new CCountedPointer<Movie>(handle.PImp);
        assert(first->RefCount == 2);
    } else {
        ++singles;
    }
#endif
}
void pause(bool on)
{
    assert(first && first->RefCount == (sharing ? 2u : 1u));
#ifdef FABLE_TEST_WHITE_BALVERINE_WITH_SPAWN
    assert(first->Data == payload && second && second->Data == nested && second->RefCount == 1);
#endif
    if (on) return;
    if (checks != cancel) ++complete;
    else ++interrupted;
}
void report()
{
    finish();
    assert(complete && started == complete + interrupted);
    assert(singles && singles == shared && started == singles + shared);
    printf("movie starts %d single %d shared %d immediate %d nested %d normal %d interrupted %d\n",
           started, singles, shared, directDrops, nestedDrops, complete, interrupted);
}
}
}

#endif
#ifdef FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#endif
inline CBaseObject& CBaseObject::operator=(const CBaseObject& rhs){assert(this==entry && &rhs==actor);++assignments;return *this;}
struct AssignmentProbe : CBaseObject {
    void check(const CBaseObject& rhs){ CBaseObject::operator=(rhs); }
};
template<class T> struct Slots : T { virtual ~Slots() {} };
template struct Slots<Handle>;
template struct Slots<CScriptThing>;
inline bool Handle::IsValid() const {assert(this==actor);return valid!=0;}
inline void Handle::Release(){assert(valid && this==actor);++drops;}
inline void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
inline bool Handle::IsPerformingScriptTask() const {assert(this==actor);if(!waiting)return false;--waiting;return true;}
inline void Handle::PlayAnimation(const CCharString& key,bool a,bool b,bool c,bool d,bool e,bool f,bool g){
    assert(this==actor && !strcmp(text(key),"HOWL") && !a && !b && !c && d && !f && !g);
    assert(e==NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations && paused && sounds==animated+1);
    ++animated;waiting=length;
}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating(){assert(this==quest && ++checks<100);return checks==cancel;}
#endif
inline bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a,const CScriptThing& b,float n){
    if(parentPlay){assert(&a==hero && &b==boss && n==8);return true;}
    assert(&a==marker && &b==hero && n==10);return (mode&(1<<rounds))!=0;
}
#ifndef FABLE_TEST_WITH_CAST
template<> Cast::~map(){}
#endif
template<> inline Handle& Cast::operator[](const CCharString& name){
    assert(!strcmp(text(name),"BALV") && (parentPlay || randoms==1));return *entry;
}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString& name,Cast&,std::map<CCharString,bool>* b,std::map<CCharString,CCharString>* c,bool e,bool f){
    assert(!b && !c && !e && f && paused && !scenes++ && assignments==1);
    if(parentPlay){assert(!strcmp(text(name),"CS_WBW_DRINK"));return;}
    assert(!strcmp(text(name),mode&1?"CS_WBW_FIRSTSPAWNB":"CS_WBW_FIRSTSPAWN"));
}
namespace {
void FABLE_FASTCALL step(Game* g,void*){assert(g==&game && ++frames<64);thread[5]=frames==cancel;}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*){assert(g==&game);return hero;}
void FABLE_FASTCALL boost(Game* g,void*,const CScriptThing& t,float value,bool b){
    assert(g==&game && &t==boss && value==250 && !b && !initial++);
}
float FABLE_FASTCALL health(Game* g,void*,const CScriptThing& t){
    assert(g==&game && &t==boss && initial && vulnerable);
    if(++reads<=2)return 403.f;
    int pos=(reads-3)%(delay+1);
    return float(303-100*rounds)+(pos==delay?-.25f:0.f);
}
void FABLE_FASTCALL dropMarker(void* data)
{
    assert(data==hero);
    ++swaps;
}
CScriptThing* FABLE_FASTCALL lookup(Game* g,void*,CScriptThing* out,const CCharString& name){
    if(parentPlay){assert(g==&game);return new(out) CScriptThing;}
    assert(g==&game && rounds<3);
    if(!strcmp(text(name),"MK_WBW_FIRSTSPAWN")){marker=out;assert(primary++==rounds);}
    else{assert(!strcmp(text(name),"MK_WBW_FIRSTSPAWNB") && (mode&(1<<rounds)));++backup;}
    new(out) CScriptThing;
    if (marker != out) {
        out->PImp.Data = hero;
        out->PImp.Info = new CCPPointerInfo(1,dropMarker,hero);
    }
    return out;
}
CScriptThing* FABLE_FASTCALL choose(Game* g,void*,CScriptThing* out,const CCharString& name){
    assert(g==&game && !strcmp(text(name),"WBWW_SoldierBalverine") && rounds==1 && !randoms++);
    return new(out) CScriptThing;
}
CScriptThing* FABLE_FASTCALL create(Game* g,void*,CScriptThing* out,const CCharString& kind,const C3DVector&,const CCharString& key,bool b){
    assert(g==&game && !strcmp(text(kind),"CREATURE_BALVERINE_01") && !strcmp(text(key),"WBWW_SoldierBalverine") && !b);
    assert(vulnerable && ++spawned<7);
    if(mode&(1<<rounds)){
        assert(marker->PImp.Data==hero && marker->PImp.Info->RefCount==1 && swaps==backup-1);
    } else assert(!marker->PImp.Data && !marker->PImp.Info);return new(out) CScriptThing;
}
void FABLE_FASTCALL aim(Game* g,void*,const CScriptThing&,const CScriptThing& t){
    if (parentPlay) { assert(g==&game && &t==hero && ++targeted==1); return; }
    assert(g==&game && &t==hero && ++targeted==spawned);
}
void FABLE_FASTCALL damage(Game* g,void*,const CScriptThing& t,bool b){
    assert(g==&game && &t==boss && b!=vulnerable && !paused);
    if(b)++rounds;
    else assert(spawned==(rounds+1)*(rounds+2)/2);
    vulnerable=b;
}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing& t,Handle& h,EScriptAIPriority p){
    assert(g==&game && (&t==boss)==!vulnerable && p==SCRIPT_AI_PRIORITY_HIGHEST);
    actor=&h;++stages;return true;
}
void FABLE_FASTCALL begin(Game* g,void*,const CCharString& key,Movie& h){MovieTest::begin(h);
    assert(g==&game && !*text(key) && ++clips==stages && !paused);
}
void FABLE_FASTCALL freeze(Game* g,void*,bool b){
    assert(g==&game && int(b)!=paused);MovieTest::pause(b);paused=b;
}
void FABLE_FASTCALL wait(Game* g,void*,float n){
    assert(g==&game && n==(paused && vulnerable?0.1f:0.2f));++pauses;
}
void FABLE_FASTCALL attack(Game* g,void*,const CScriptThing& t,const CScriptThing& who,bool a,bool b){
    assert(g==&game && &t==boss && &who==hero && a && b && paused && !vulnerable);++attacks;
}
unsigned long FABLE_FASTCALL sound(Game* g,void*,const CScriptThing& t,const CCharString& key){
    assert(g==&game && &t==boss && !strcmp(text(key),"SND_LONGWOLFHOWL_01") && ++sounds==attacks);return 11;
}
void FABLE_FASTCALL reset(Game* g,void*){assert(g==&game && paused && ++camera==clips);}
#ifdef FABLE_TEST_WHITE_BALVERINE_WITH_SPAWN
int one(int stop){
    thread[5]=0;cancel=stop;checks=reads=rounds=stages=spawned=targeted=attacks=animated=waiting=frames=0;
    primary=backup=clips=randoms=assignments=scenes=drops=sounds=pauses=camera=swaps=initial=0;
    vulnerable=true;quest->SpawnBalverines();MovieTest::finish();
    assert(!strings && !paused && things==3 && objects==1);
    if(!stop){
        assert(rounds==3 && primary==3 && backup==(mode&1)+((mode>>1)&1)+(mode>>2) && swaps==backup);
        assert(vulnerable && spawned==6 && targeted==6 && pauses==13 && camera==4 && stages==4 && clips==4);
        assert(animated==3 && sounds==3 && attacks==3 && drops==3*valid && randoms==1 && scenes==1);
        assert(frames==3*(delay+1+length) && reads==2+3*(delay+1));
    }else{
#ifndef FABLE_TEST_WITH_THREAD_OWNER
        assert(checks==stop);
#else
        assert(frames==stop);
#endif
    }
    ++cases;return checks;
}
#endif
}
template<class T> static void require(T ptr){assert(ptr!=0);}
namespace {
int music,hidden,done,failed,parentCases;
void FABLE_FASTCALL bossMusic(Game* g,void*,EMusicSetType type,bool b,bool c){
    assert(g==&game && type==MUSIC_SET_BOSS && !b && !c && !music++);
}
void FABLE_FASTCALL hide(Game* g,void*,bool value){assert(g==&game && !value && done==1 && !hidden++);}
CCharString* FABLE_FASTCALL active(Game* g,void*,CCharString* out){
    assert(g==&game && music==1);
    return new(out) CCharString("CurrentQuest");
}
void FABLE_FASTCALL fail(Game* g,void*,const CCharString& key,bool first,const CWideString&,bool last){
    assert(g==&game && !strcmp(text(key),"CurrentQuest") && first && last && !failed++);
}
void FABLE_FASTCALL finishQuest(Game* g,void*,const CCharString& key,unsigned long n){
    assert(g==&game && !strcmp(text(key),"CurrentQuest") && !n && !done++);
}
}
int main(){
    slots[7]=(void*)step;slots[8]=(void*)start;slots[70]=(void*)getHero;slots[72]=(void*)lookup;slots[74]=(void*)choose;
    slots[91]=(void*)create;slots[264]=(void*)health;slots[265]=(void*)boost;slots[370]=(void*)begin;
    slots[376]=(void*)wait;slots[379]=(void*)freeze;slots[416]=(void*)reset;slots[451]=(void*)aim;
    slots[460]=(void*)attack;slots[516]=(void*)damage;slots[690]=(void*)sound;
    *reinterpret_cast<Game**>(image.data+0x40)=&game;
    *reinterpret_cast<void**>(image.data+0x2c)=thread;
    require(&IsDistanceBetweenThingsUnder);require(&Cast::operator[]);require(&RunCutsceneMacro);
    require(&CScriptBase::IsActiveThreadTerminating);require(&Handle::IsValid);require(&Handle::Release);
    require(&AssignmentProbe::check);
#ifdef FABLE_TEST_WHITE_BALVERINE_WITH_SPAWN
    require(&Handle::operator=);require(&CScriptThing::operator=);
    {Movie m;Cast cast;CCharString sample("");}
#endif
    {

    slots[271]=(void*)region;slots[64]=(void*)post;slots[558]=(void*)generators;
    slots[11]=(void*)loaded;slots[477]=(void*)persistent;slots[296]=(void*)goal;
    require(&CScriptBase::AddSpawnedFunction);require(&CScriptBase::AddEntityScriptBinding);
    require(&CScriptBase::PostAddScriptedEntities);
    AssignmentProbe probe;
    CCharString x("test");CCharString y(x);
    CWideString w(L"test");
    CSpawnedFuncBase b(x,0);
    { CScriptBase empty; }
    }
    {
#ifdef FABLE_TEST_WHITE_BALVERINE_WITH_SPAWN
    // The real actor contributes one CBaseObject and its CBaseClass subobject.
    Handle held; entry=&held;
    const int liveObjects = 1;
#else
    const int liveObjects = 0;
    union Storage { double align; unsigned char data[sizeof(Handle)]; } receiver={0};
    entry=reinterpret_cast<Handle*>(receiver.data);
#endif
    CScriptThing target;hero=&target;
    slots[281]=(void*)finishQuest; slots[289]=(void*)fail; slots[321]=(void*)hide;
    slots[655]=(void*)active; slots[696]=(void*)bossMusic;
    union Master { double align; unsigned char data[sizeof(NScript::CQ_SunnyvaleMasterData)]; } storage={0};
    NScript::CQ_SunnyvaleMasterData* master=reinterpret_cast<NScript::CQ_SunnyvaleMasterData*>(storage.data);
    *reinterpret_cast<NScript::CQ_SunnyvaleMasterData**>(image.data+0x44)=master;
    boss=new(&quest->WhiteBalverine) CScriptThing;
    for (int sharing=0; sharing!=2; ++sharing)
    for (int success=0; success!=2; ++success)
    for (valid=0; valid!=2; ++valid)
    for (int stop=0; stop<=4; ++stop) {
        parentPlay=1; jobs=1;
        music=hidden=done=failed=drops=targeted=0;
        regions=batch=posted=objectives=stages=clips=scenes=checks=assignments=0;
        MovieTest::sharing=sharing;vulnerable=false;cancel=stop;
        quest->MissionFailed=!success; quest->MissionSucceeded=success!=0;
        master->WhiteBalverineFinished=false;
        quest->Quest::Main();
        assert(posted==2 && batch==3 && checks==(stop?stop:4));
        bool movie=stop!=1;
        bool started=movie && stop!=2;
        assert(jobs==(movie?3:1) && objectives==int(movie) && stages==2*int(movie));
        assert(scenes==int(movie) && !paused && music==int(started));
        assert(targeted==music && drops==valid*music && done==int(!stop) && hidden==done);
        assert(failed==int(!stop && !success));
        assert(master->WhiteBalverineFinished==(!stop && success));
        MovieTest::finish();
        for(int index=1; index<jobs; ++index) delete static_cast<CSpawnedFuncBase*>(work[index]);
        assert(!strings && things==2+liveObjects && objects==liveObjects);
        ++parentCases;
    }
#ifdef FABLE_TEST_WHITE_BALVERINE_WITH_SPAWN
    parentPlay=0;quest=reinterpret_cast<Quest*>(image.data);

    for (MovieTest::sharing = 0; MovieTest::sharing <= 1; ++MovieTest::sharing)
    for(mode=0;mode<8;++mode)for(delay=0;delay<4;++delay)
    for(length=0;length<4;++length)for(valid=0;valid<2;++valid){
        NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations=valid!=0;
        int n=one(0);
#ifdef FABLE_TEST_WITH_THREAD_OWNER
        n=frames;
#endif
        for(int i=1;i<=n;++i)one(i);
    }

#endif
    MovieTest::report();
    boss->~CScriptThing();
    assert(!strings && things==1+liveObjects && objects==liveObjects);
    }
    assert(!strings && !objects && !things);
    printf("00e18630_TEST PASS %d parent cases and %d linked Spawn cases\n",parentCases,cases);
    return 0;
}
