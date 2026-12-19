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
struct FanProbe;
#define private private: friend struct FanProbe; private
#define protected protected: friend struct FanProbe; protected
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
inline bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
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
typedef Quest::CFanMarker Marker;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
CGameScriptInterfaceBase* pDSTGame;
namespace {
struct Game{void** table;};
void* slots[586];
Game game={slots};
union Script {double align;unsigned char data[sizeof(Quest)];} image;
union Actor {double align;unsigned char data[sizeof(Marker)];} entity;
Quest* parent=reinterpret_cast<Quest*>(image.data);
Marker* marker=reinterpret_cast<Marker*>(entity.data);
CScriptThing *hero,*me,*people[3];
Handle* roles[3];
int attack,locked,alive,valid,wait,earlyGoal,delay;
int strings,objects,cases,checks,stop,frames,found,started,clips,paused,spoken,remaining,released,kills;
int predicates,registered,expired,clockLeft,writes,late,early,visited,invited,lines,speaker,listener,recipient,helmet,polled,idling;
bool completed;
const char* text(const CCharString& s){return *reinterpret_cast<const char* const*>(&s);}
bool poll(){assert(++checks<450);return stop?checks==stop:idling==2;}
int actor(const CScriptThing& t){
    for(int i=0;i<3;++i)if(people[i]==&t)return i;
    assert(&t==hero);return 3;
}
int role(const Handle* h){
    for(int i=0;i<started;++i)if(roles[i]==h)return i;
    abort();
}
const char* hits[]={"TEXT_QST_005_V2_FAN_OAKVALE_CHAT_HIT","TEXT_QST_005_V2_FAN_BOWERSTONE_CHAT_HIT","TEXT_QST_005_V2_FAN_HOOK_COAST_CHAT_HIT"};
}
struct FanProbe{
    static void verifyFactory(const CScriptThing& who) {
        unsigned long storage[sizeof(NScript::CQ_SunnyvaleMasterData)/4+1]={0};
        for (unsigned i=0; i<4096; ++i) {
            CScriptDataBase* data=(i&1) ? reinterpret_cast<CScriptDataBase*>(storage) : 0;
            CCountedPointer<CEntityScriptBase> instance=Marker::Alloc(*parent,data,who);
            Marker* child=static_cast<Marker*>(instance.Data);
            assert(child && instance.Info && instance.Info->RefCount==1 && instance.Info->Data==child);
            assert(&child->ParentClass==parent && (void*)child->PMasterData==(void*)data);
            assert(&child->Game==pDSTGame && &child->Me!=&who);
            if (i&2) instance.Info->DeleteFunc=releaseStorage;
            
        }
    }
    static void FABLE_FASTCALL releaseStorage(void* value) {
        typedef void* (FABLE_FASTCALL *Deleting)(void*,void*,unsigned);
        Deleting dispose=reinterpret_cast<Deleting>((*static_cast<void***>(value))[0]);
        assert(dispose(value,0,0)==value);
        ::operator delete(value);
    }
    static void run(){marker->Marker::Main();}};
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseObject::CBaseObject():IntelligentPointer(0){++objects;}
inline CBaseObject::~CBaseObject(){assert(--objects>=0);}
inline void CBaseObject::Validate() const{abort();}
inline CScriptThing::CScriptThing(){}
inline bool CScriptThing::IsAlive() const{return true;}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
inline void CEntityScriptBase::Init(){abort();}
inline void CEntityScriptBase::OnInterrupted(){abort();}
inline void CEntityScriptBase::OnPredicateFail(){abort();}
inline void CEntityScriptBase::OnPersist(CPersistContext&){abort();}
static int destroyed;
inline CEntityScriptBase::~CEntityScriptBase(){++destroyed;}
inline CScriptBase* Marker::GetParentScript() const{abort();}
inline void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& p){
    assert(this==marker && !predicates++ && p());
}
inline bool Handle::IsValid() const {assert(parent->FansCanLeaveNow);++polled;return (valid & (1<<role(this)))!=0;}
inline void Handle::Release(){assert(valid & (1<<role(this)));released|=1<<role(this);}
inline void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
inline void Handle::Speak(const CScriptThing& t,const char* s,ETextGroupSelectionMethod m,bool a,bool b,bool c){
    assert(&t==hero && m==GROUP_SELECT_NONE && !a && b && !c && paused && role(this)==recipient);
    assert((alive & (1<<recipient)) && !strcmp(s,hits[recipient]) && !remaining);
    spoken|=1<<recipient;remaining=wait;
}
inline bool Handle::IsPerformingScriptTask() const {assert(role(this)==recipient && paused);if(!remaining)return false;--remaining;return true;}
inline CScriptThing Handle::GetScriptThing() const{assert(paused && role(this)==++recipient);return CScriptThing();}
inline bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& t,const CScriptThing& other,float f){
    assert(&t==me && &other==hero && f==4 && registered && !parent->PlayerAttackedFans);return ++visited>delay;
}
#ifndef FABLE_TEST_WITH_FAN_THREAD
inline bool CEntityScriptBase::IsActiveThreadTerminating() const {assert(this==marker);return poll();}
#else
namespace {
unsigned char process[64];
void* methods[7];
CScriptBase* FABLE_FASTCALL getParent(Marker* e,void*){assert(e==marker);process[5]=poll();return parent;}
}
#endif
namespace {
void FABLE_FASTCALL step(Game* g,void*){
    assert(g==&game && predicates && ++frames<200);
    if(clockLeft>0)--clockLeft;
    if(parent->FansCanLeaveNow || parent->ArenaOver)++idling;
    if(registered && !paused && ((attack==1 && early==earlyGoal) || (attack==2 && completed && late==2)))
        parent->PlayerAttackedFans=true;
}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*){assert(g==&game);return hero;}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing& t,Handle& h,EScriptAIPriority p){
    assert(g==&game && p==SCRIPT_AI_PRIORITY_HIGHEST && started<3 && actor(t)==started);
    roles[started++]=&h;return true;
}
void FABLE_FASTCALL kill(Game* g,void*,const CScriptThing& t,bool a,bool b){
    int order[]={0,2,1};assert(g==&game && b && a==(kills>=3) && order[kills%3]==actor(t));++kills;
}
CScriptThing* FABLE_FASTCALL find(Game* g,void*,CScriptThing* out,const CCharString& k){
    const char* names[]={"OakvaleFan","BowerstoneFan","HookCoastFan"};
    assert(g==&game && found<3 && !strcmp(text(k),names[found]));people[found++]=out;return new(out) CScriptThing(*hero);
}
bool FABLE_FASTCALL done(Game* g,void*,const CCharString& k){
    assert(g==&game && !strcmp(text(k),"Q_Arena") && !completed);
    completed=attack!=1 && early==earlyGoal;return completed;
}
void FABLE_FASTCALL begin(Game* g,void*,const CCharString& key,Movie&){
    assert(g==&game && !*text(key) && !paused && started==3 && !clips++);
    assert(attack==2 || (!locked && parent->InHitCutsceneAlready));
}
void FABLE_FASTCALL freeze(Game* g,void*,bool b){assert(g==&game && int(b)!=paused);paused=b;}
float FABLE_FASTCALL health(Game* g,void*,const CScriptThing&){assert(g==&game && paused);return (alive & (1<<recipient))?0.5f:0.f;}
long FABLE_FASTCALL acquire(Game* g,void*){assert(g==&game && kills==3 && !registered++);return 37;}
void FABLE_FASTCALL closeTimer(Game* g,void*,long i){assert(g==&game && i==37 && registered && !expired++);}
void FABLE_FASTCALL set(Game* g,void*,long i,long v){assert(g==&game && i==37 && v==(writes?3:0));++writes;clockLeft=v;}
long FABLE_FASTCALL get(Game* g,void*,long i){assert(g==&game && i==37 && !expired);return clockLeft;}
long FABLE_FASTCALL beginChat(Game* g,void*,const CScriptThing& t,bool a,bool b){
    assert(g==&game && !a && !b && (started || clockLeft==0));speaker=actor(t);invited=0;return 52;
}
void FABLE_FASTCALL invite(Game* g,void*,long i,const CScriptThing& t){
    assert(g==&game && i==52);listener=actor(t);
    if(started){int order[]={2,1,3};assert(invited<3 && listener==order[invited]);}
    ++invited;
}
void FABLE_FASTCALL say(Game* g,void*,long i,const CCharString& k,bool b,const CScriptThing& t,const CScriptThing& other){
    assert(g==&game && i==52 && !b);
    if(started){
        int order[]={0,2,1};
        assert(locked && attack==1 && invited==3 && lines<3 && speaker==0 && &other==hero);
        assert(!strcmp(text(k),hits[lines]) && actor(t)==order[lines]);++lines;return;
    }
    const char* ordinals[]={"FIRST","SECOND","THIRD","FOURTH","FIFTH","SIXTH","SEVENTH","EIGTH","NINTH","TENTH","ELEVENTH","TWELFTH","OAKVALE_INSULT","BOWERSTONE_INSULT"};
    const char* before[]={"10","01","20","20","12","02","10","01","10","01","10","01","10","01"};
    const char* after[]={"01","12","01","21","02","21","12"};
    int n=completed?late++:early++;if(n>=14)n=12+n%2;
    assert(invited==1 && actor(t)==speaker && actor(other)==listener && (!completed || n<7));
    const char* pair=completed?after[n]:before[n];
    assert(pair[0]-'0'==speaker && pair[1]-'0'==listener);
    char expected[96];sprintf(expected,"TEXT_QST_005_V2_FAN_%s_CHAT_%s",completed?"LATE":"EARLY",ordinals[n]);
    assert(!strcmp(text(k),expected));
}
void FABLE_FASTCALL equip(Game* g,void*,const CScriptThing& t,const CCharString& k){
    assert(g==&game && actor(t)==0 && !strcmp(text(k),"OBJECT_HERO_HELMET_CHAINMAIL") && late==1 && !helmet++);
}
int one(int cancel){
    stop=cancel;checks=frames=found=started=clips=paused=spoken=remaining=released=kills=0;
    predicates=registered=expired=clockLeft=writes=late=early=visited=invited=lines=helmet=polled=idling=0;
    recipient=-1;completed=false;parent->FansCanLeaveNow=attack==3;parent->InHitCutsceneAlready=locked!=0;
    parent->PlayerAttackedFans=parent->OakvaleInsult=parent->ArenaOver=false;
    FanProbe::run();
    assert(!strings && !paused && !objects && expired==registered && predicates==1);
    if(stop)assert(checks==stop);
    else{
        bool hit=attack==1 || attack==2, movie=hit && (attack==2 || !locked);
        assert(kills==(attack==3?3:6) && writes==1+early+late && early==(attack==3?0:earlyGoal));
        assert(late==(attack==2?2:attack==0?7:0) && helmet==(late!=0) && idling==2);
        assert(started==(hit?3:0) && polled==started && released==(hit?valid:0));
        assert(clips==int(movie) && spoken==(movie?alive:0) && lines==(hit && !movie?3:0));
        assert(parent->ArenaOver==(attack==0) && parent->OakvaleInsult==(early>=9));
        assert(parent->InHitCutsceneAlready==(locked!=0) && parent->FansCanLeaveNow==(attack!=0));
    }
    ++cases;return checks;
}
}
template<class T> static void require(T p){assert(p!=0);}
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
typedef ArenaScript::CEntranceGuard2 Guard;
inline CScriptBase* Guard::GetParentScript() const{abort();}
inline void Guard::Init(){abort();}
template struct ServiceTable<Guard>;
template struct ServiceTable<Marker>;
int main(){
    require(&CEntityScriptBase::SetPredicate);require(&IsDistanceBetweenThingsUnder);

    { CScriptBase base; }
    require(&Farm::RegisterMain);require(&Farm::Main);
    require(&Farm::Init);require(&Farm::OnPersist);
    require(&CEntityScriptBase::OnPersist);require(&CEntityScriptBase::Init);
    require(&CEntityScriptBase::OnInterrupted);require(&CEntityScriptBase::OnPredicateFail);

    require(&CEntityScriptBase::IsActiveThreadTerminating);require(&CEntityScriptBase::SetPredicate);
    require(&Handle::IsValid);require(&Handle::Release);require(&IsDistanceBetweenThingsUnder);
    slots[7]=(void*)step;slots[8]=(void*)start;slots[70]=(void*)getHero;slots[72]=(void*)find;
    slots[87]=(void*)acquire;slots[88]=(void*)closeTimer;slots[89]=(void*)set;slots[90]=(void*)get;
    slots[264]=(void*)health;slots[286]=(void*)done;slots[364]=(void*)beginChat;slots[365]=(void*)invite;
    slots[366]=(void*)say;slots[370]=(void*)begin;slots[379]=(void*)freeze;slots[517]=(void*)kill;slots[585]=(void*)equip;
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<Game**>(entity.data+4)=&game;*reinterpret_cast<Game**>(image.data+0x40)=&game;
    *reinterpret_cast<Quest**>(entity.data+20)=parent;
#ifdef FABLE_TEST_WITH_FAN_THREAD
    *reinterpret_cast<void***>(entity.data)=methods;methods[3]=(void*)getParent;
    *reinterpret_cast<void**>(image.data+0x2c)=process;
#endif
    CScriptThing who;hero=&who;
    *reinterpret_cast<Game**>(image.data+0x40)=&game;
    FanProbe::verifyFactory(who);
    assert(destroyed==4096);
    me=new(entity.data+8) CScriptThing(who);
    {CCharString s("");BaseCheck base;}
    for(attack=0;attack<=3;++attack)for(locked=0;locked<2;++locked)for(alive=0;alive<8;++alive)
    for(valid=0;valid<8;++valid)for(wait=0;wait<=2;wait+=2){
        earlyGoal=(valid*3+alive)%18;delay=(valid+alive)%4;
        int n=one(0);for(int j=1;j<n;++j)one(j);
    }
    me->~CScriptThing();printf("00cf4ea0_TEST PASS PASS_00cf4ea0 %d conversation, attack and cancellation cases, 4096 factory and delete cases\n",cases);return 0;
}
