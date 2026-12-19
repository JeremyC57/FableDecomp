#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_ARENA_FACTORY_PASS33
#define FABLE_TEST_ARENA_SCRIPT_BASE_PASS33
#define FABLE_TEST_FIREHEART_VILLAGER_PASS33
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
struct GuardProbe;
#define private private: friend struct GuardProbe; private
#define protected protected: friend struct GuardProbe; protected
// Use the test-only abstract entity and counted-block declarations.
#define FABLE_TEST_RESTART_MARKER_PASS33
#define FABLE_TEST_ORCHARD_QUEST_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_HobbeToothContestScript.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/TRetVoid.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/fable_script_animation_defaults.h"
#include "engine/fable_script_distance.h"
#include <stdlib.h>


#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_FANMARKER
#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_ENTRANCEGUARD2_INLINE
#define FABLE_RETAIL_ARENA_GUARD_MAIN_DECL_PASS33
template<> CCountedPointer<CEntityScriptBase>::~CCountedPointer();
#include "engine/CQ_ArenaHoldingScriptScript.h"
#undef private
#undef protected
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
inline CCharString CScriptThing::GetDataString() const { abort(); }
inline const C3DVector& CScriptThing::GetPos() const { abort(); }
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

typedef NScript::CQ_ArenaHoldingScriptScript Quest;
typedef Quest::CEntranceGuard2 Guard;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
CGameScriptInterfaceBase* pDSTGame;
namespace {
struct Game{void** table;};
void* slots[845];
Game game={slots};
union Script {double align;unsigned char data[sizeof(Quest)];} image;
union Actor {double align;unsigned char data[sizeof(Guard)];} entity;
Quest* parent=reinterpret_cast<Quest*>(image.data);
Guard* guard=reinterpret_cast<Guard*>(entity.data);
CScriptThing *hero,*me;
Handle* role;
int first,second,locked,alive,delay,wait,wasValid;
int strings,things,objects,cases,checks,stop,frames,attempts,setup,clips,paused,spoken,remaining,turns,released,healed,camera,events,markers;
bool valid;
int kind(){return events==1?first:second;}
bool attacked(int e){return (e==3 || e==4) && !locked;}
bool talks(int e){return e==1 || e==2;}
const char* text(const CCharString& s){return *reinterpret_cast<const char* const*>(&s);}
bool poll(){assert(++checks<100);return stop?checks==stop:events==2 && !paused && frames==delay+2+spoken*wait;}
}
struct GuardProbe{
    static void verifyFactory(const CScriptThing& who) {
        unsigned long storage[sizeof(NScript::CQ_SunnyvaleMasterData)/4+1]={0};
        for (unsigned i=0; i<4096; ++i) {
            CScriptDataBase* data=(i&1) ? reinterpret_cast<CScriptDataBase*>(storage) : 0;
            CCountedPointer<CEntityScriptBase> instance=Guard::Alloc(*parent,data,who);
            Guard* child=static_cast<Guard*>(instance.Data);
            assert(child && instance.Info && instance.Info->RefCount==1 && instance.Info->Data==child);
            assert(&child->ParentClass==parent && (void*)child->PMasterData==(void*)data);
            assert(&child->Game==pDSTGame && &child->Me!=&who);
            if (i&2) instance.Info->DeleteFunc=releaseStorage;
            ++things; // The production copy constructs another live actor.
        }
    }
    static void FABLE_FASTCALL releaseStorage(void* value) {
        typedef void* (FABLE_FASTCALL *Deleting)(void*,void*,unsigned);
        Deleting dispose=reinterpret_cast<Deleting>((*static_cast<void***>(value))[0]);
        assert(dispose(value,0,0)==value);
        ::operator delete(value);
    }
    static void run(){guard->Guard::Main();}};
inline CBaseClass::CBaseClass(){++things;}
inline CBaseClass::~CBaseClass(){assert(--things>=0);}
inline CBaseObject::CBaseObject():IntelligentPointer(0){++objects;}
inline CBaseObject::~CBaseObject(){assert(--objects>=0);}
inline void CBaseObject::Validate() const{abort();}
inline CScriptThing::CScriptThing(){}
inline bool CScriptThing::IsAlive() const{abort();}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString& k) const{
    assert(this==me && !strcmp(text(k),"SCRIPT_NAME_HERO") && turns && !paused && ++events<=2);return talks(kind());
}
inline bool CScriptThing::MsgIsHitBy(const CCharString& k) const{
    assert(this==me && !strcmp(text(k),"SCRIPT_NAME_HERO") && !talks(kind()));return kind()==3;
}
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& k) const{
    assert(this==me && !strcmp(text(k),"SCRIPT_NAME_HERO") && kind()!=3);return kind()>=4;
}
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a,const CCharString& k) const{
    assert(this==me && !strcmp(text(k),"SCRIPT_NAME_HERO") && a==HERO_ABILITY_HEAL_LIFE_SPELL && kind()>=4);return kind()==5;
}
inline bool Handle::IsValid() const {role=const_cast<Handle*>(this);return valid;}
inline void Handle::Release(){assert(valid && this==role);valid=false;++released;}
inline void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
inline void Handle::Speak(const CScriptThing& t,const char* s,ETextGroupSelectionMethod m,bool a,bool b,bool c){
    assert(this==role && &t==hero && m==GROUP_SELECT_NONE && !a && b && !c && paused && alive);
    const char* message=kind()==1?(events==2 && first==1?"GREETING_AGAIN":"GREETING"):kind()==2?"RETURN_WELL_DONE":"ATTACKED";
    const char prefix[]="TEXT_QST_005_V2_ENTRANCE_GUARD2_";
    assert(!strncmp(s,prefix,sizeof(prefix)-1) && !strcmp(s+sizeof(prefix)-1,message));
    ++spoken;remaining=wait;
}
inline bool Handle::IsPerformingScriptTask() const {assert(this==role && paused);if(!remaining)return false;--remaining;return true;}
inline CScriptThing Handle::GetScriptThing() const{assert(this==role && valid && paused);return CScriptThing();}
#ifndef FABLE_TEST_WITH_GUARD_THREAD
inline bool CEntityScriptBase::IsActiveThreadTerminating() const {assert(this==guard);return poll();}
#else
namespace {
unsigned char process[64];
void* methods[6];
CScriptBase* FABLE_FASTCALL getParent(Guard* e,void*){assert(e==guard);process[5]=poll();return parent;}
}
#endif
namespace {
void FABLE_FASTCALL step(Game* g,void*){assert(g==&game && ++frames<120);}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*){assert(g==&game && paused && alive);return hero;}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing& t,Handle& h,EScriptAIPriority p){
    assert(g==&game && p==SCRIPT_AI_PRIORITY_HIGHEST && &t==me && !valid && &h==role);
    if(attempts++<delay)return false;
    return valid=true;
}
void FABLE_FASTCALL faction(Game* g,void*,const CScriptThing& t,const CCharString& k){
    assert(g==&game && &t==me && valid && !strcmp(text(k),"FACTION_HERO") && setup++==0);
}
void FABLE_FASTCALL kill(Game* g,void*,const CScriptThing& t,bool a,bool b){assert(g==&game && &t==me && !a && !b && setup++==1);}
void FABLE_FASTCALL combo(Game* g,void*,const CScriptThing& t,bool a){assert(g==&game && &t==me && !a && setup++==2);}
void FABLE_FASTCALL push(Game* g,void*,CScriptThing t,bool a){++things;assert(g==&game && !a && setup++==3);}
CScriptThing* FABLE_FASTCALL marker(Game* g,void*,CScriptThing* out,const CCharString& k){
    assert(g==&game && !strcmp(text(k),"GuardStareMarker") && setup==4 && markers++==turns);
    return new(out) CScriptThing;
}
void FABLE_FASTCALL face(Game* g,void*,const CScriptThing& t,const CScriptThing&,bool a){
    assert(g==&game && &t==me && !a && markers==turns+1 && !remaining && paused==int(turns!=0));++turns;
}
bool FABLE_FASTCALL completed(Game* g,void*,const CCharString& k){
    assert(g==&game && !strcmp(text(k),"Q_Arena") && talks(kind()));return kind()==2;
}
void FABLE_FASTCALL begin(Game* g,void*,const CCharString& key,Movie&){
    assert(g==&game && !*text(key) && !paused && (talks(kind()) || attacked(kind())));
    assert(parent->InHitCutsceneAlready==(locked || attacked(kind())));++clips;
}
void FABLE_FASTCALL freeze(Game* g,void*,bool b){assert(g==&game && int(b)!=paused);paused=b;}
float FABLE_FASTCALL health(Game* g,void*,const CScriptThing&){assert(g==&game && paused);return alive?0.5f:0.f;}
void FABLE_FASTCALL reset(Game* g,void*){assert(g==&game && paused && attacked(kind()) && camera++==healed);}
void FABLE_FASTCALL heal(Game* g,void*,const CScriptThing& t,float v,bool a){
    assert(g==&game && &t==me && !a && v==100 && paused && parent->InHitCutsceneAlready && ++healed==camera);
}
int one(int cancel){
    stop=cancel;checks=frames=attempts=setup=clips=paused=spoken=remaining=turns=released=healed=camera=events=markers=0;
    parent->InHitCutsceneAlready=locked!=0;valid=wasValid!=0;role=0;GuardProbe::run();
    assert(!strings && !paused && !objects && things==2 && released==wasValid);
    if(stop)assert(checks==stop);
    else{
        int hits=int(attacked(first))+attacked(second);
        int movies=hits+talks(first)+talks(second);
        assert(valid && setup==4 && clips==movies && spoken==alive*movies && events==2);
        assert(healed==hits && markers==turns && turns==movies+1 && parent->InHitCutsceneAlready==(locked!=0));
        assert(frames==delay+2+spoken*wait && attempts==delay+1);
    }
    ++cases;return checks;
}
}
template<class T> static void require(T p){assert(p!=0);}

inline void CEntityScriptBase::Init(){abort();}
inline void CEntityScriptBase::OnInterrupted(){abort();}
inline void CEntityScriptBase::OnPredicateFail(){abort();}
inline void CEntityScriptBase::OnPersist(CPersistContext&){abort();}
static int destroyed;
inline CEntityScriptBase::~CEntityScriptBase(){++destroyed;}
inline CScriptBase* Guard::GetParentScript() const{abort();}
inline void Guard::Init(){abort();}
namespace NGlobalConsole {bool GDefaultToUsingPhysicsInCutsceneAnimations;}
typedef NScript::CQ_HobbeToothContestScript Farm;
typedef Farm::COrchardFarmFarmer Farmer;
struct BaseCheck : CBaseObject {};
// The parent comes from the real script factory. Unused script slots are fixture services.
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CScriptBase::CScriptBase() {}
inline CScriptBase::~CScriptBase() {}
inline void CScriptBase::Main() {abort();}
inline void CScriptBase::Init() {abort();}
inline void CScriptBase::RegisterMain() {abort();}
inline void CScriptBase::OnPersist(CPersistContext&) {abort();}
inline void Farm::RegisterMain() {abort();}
inline void Farm::Init() {abort();}
inline void Farm::Main() {abort();}
inline void Farm::OnPersist(CPersistContext&) {abort();}
// Qualified calls keep the four unused script services selectable in the fixture.
template<class T> struct ScriptServices {
    void registerMain(T& s) { s.T::RegisterMain(); }
    void main(T& s) { s.T::Main(); }
    void init(T& s) { s.T::Init(); }
    void persist(T& s,CPersistContext& p) { s.T::OnPersist(p); }
};
template struct ScriptServices<Farm>;
inline CScriptBase* Farmer::GetParentScript() const{abort();}
inline void Farmer::Init(){abort();}
template<class T> struct ServiceTable:T {virtual ~ServiceTable() {}};
template struct ServiceTable<Farmer>;
template struct ServiceTable<CEntityScriptBase>;
template struct ServiceTable<Handle>;
template struct ServiceTable<CScriptThing>;
typedef NScript::CQ_ArenaHoldingScriptScript ArenaScript;
typedef ArenaScript::CFanMarker Marker;
inline CScriptBase* Marker::GetParentScript() const{abort();}
inline void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase&){abort();}
inline bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing&,const CScriptThing&,float){abort();}
template struct ServiceTable<Guard>;
template struct ServiceTable<Marker>;
int main(){
    require(&CEntityScriptBase::SetPredicate);require(&IsDistanceBetweenThingsUnder);

    { CScriptBase base; }
    require(&Farm::RegisterMain);require(&Farm::Main);
    require(&Farm::Init);require(&Farm::OnPersist);
    require(&CEntityScriptBase::OnPersist);require(&CEntityScriptBase::Init);
    require(&CEntityScriptBase::OnInterrupted);require(&CEntityScriptBase::OnPredicateFail);

    require(&CEntityScriptBase::IsActiveThreadTerminating);require(&Handle::IsValid);require(&Handle::Release);
    {CCharString s("");BaseCheck base;}
    slots[7]=(void*)step;slots[8]=(void*)start;slots[70]=(void*)getHero;slots[72]=(void*)marker;
    slots[264]=(void*)health;slots[265]=(void*)heal;slots[286]=(void*)completed;
    slots[370]=(void*)begin;slots[379]=(void*)freeze;slots[416]=(void*)reset;
    slots[475]=(void*)face;slots[517]=(void*)kill;slots[526]=(void*)combo;slots[601]=(void*)faction;slots[844]=(void*)push;
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<Game**>(entity.data+4)=&game;
    *reinterpret_cast<Quest**>(entity.data+20)=parent;
#ifdef FABLE_TEST_WITH_GUARD_THREAD
    *reinterpret_cast<void***>(entity.data)=methods;methods[3]=(void*)getParent;
    *reinterpret_cast<void**>(image.data+0x2c)=process;
#endif
    CScriptThing who;hero=&who;
    *reinterpret_cast<Game**>(image.data+0x40)=&game;
    GuardProbe::verifyFactory(who);
    assert(destroyed==4096);
    me=new(entity.data+8) CScriptThing(who);++things;
    for(first=0;first<6;++first)for(second=0;second<6;++second)
    for(delay=0;delay<3;++delay)for(wait=0;wait<3;++wait)
    for(alive=0;alive<2;++alive)for(locked=0;locked<2;++locked)for(wasValid=0;wasValid<2;++wasValid){
        int n=one(0);for(int j=1;j<n;++j)one(j);
    }
    me->~CScriptThing();printf("00cf0d00_TEST PASS PASS_00cf0d00 %d guard greeting, attack and cancellation cases, 4096 factory and delete cases\n",cases);return 0;
}
