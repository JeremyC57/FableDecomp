#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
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

typedef NScript::CQ_HobbeToothContestScript Quest;
typedef Quest::COrchardFarmFarmer Farmer;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
CGameScriptInterfaceBase* pDSTGame;
namespace NGlobalConsole{bool GDefaultToUsingPhysicsInCutsceneAnimations;}
namespace {
struct Game{void** table;};
void* slots[602];
Game game={slots};
Quest* parent;
bool parentTimer;
Farmer* farmer;
CScriptThing *me,*hero;
Handle* actor;
int kind,delay,intro,talk,steps,wait,nearby,alive,strings,objects,things,checks,cancel,cases;
int frames,starts,removed,spoken,clips,factions,paused,facing,active,elapsed,remaining,cycles;
int animation,seen,reset,quick,closed,stopAfter;
bool valid;
const char* text(const CCharString& s){return *reinterpret_cast<const char* const*>(&s);}
bool poll(){assert(++checks<110);return checks==cancel;}
}

// The parent comes from the real script factory. Unused script slots are fixture services.
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CScriptBase::CScriptBase() {}
inline CScriptBase::~CScriptBase() {}
inline void CScriptBase::Main() {abort();}
inline void CScriptBase::Init() {abort();}
inline void CScriptBase::RegisterMain() {abort();}
inline void CScriptBase::OnPersist(CPersistContext&) {abort();}
inline void Quest::RegisterMain() {abort();}
inline void Quest::Init() {abort();}
inline void Quest::Main() {abort();}
inline void Quest::OnPersist(CPersistContext&) {abort();}
// Qualified calls keep the four unused script services selectable in the fixture.
template<class T> struct ScriptServices {
    void registerMain(T& s) { s.T::RegisterMain(); }
    void main(T& s) { s.T::Main(); }
    void init(T& s) { s.T::Init(); }
    void persist(T& s,CPersistContext& p) { s.T::OnPersist(p); }
};
template struct ScriptServices<Quest>;
static int created, released, retained;
template<> CCountedPointer<CEntityScriptBase>::~CCountedPointer();
#ifndef FABLE_TEST_WITH_ENTITY
inline CScriptThing::CScriptThing(const CScriptThing& other) {assert(&other==hero);++created;}
inline CEntityScriptBase::~CEntityScriptBase() {assert(this==farmer);++released;}
inline void CEntityScriptBase::OnPersist(CPersistContext&){abort();}
inline void CEntityScriptBase::Init(){abort();}
inline void CEntityScriptBase::OnInterrupted(){abort();}
inline void CEntityScriptBase::OnPredicateFail(){abort();}
inline CScriptBase* Farmer::GetParentScript() const{return &ParentClass;}
inline void Farmer::Init(){abort();}
#endif
template<class T> struct ServiceTable:T {virtual ~ServiceTable() {}};
#ifndef FABLE_TEST_WITH_ENTITY
template struct ServiceTable<Farmer>;
template struct ServiceTable<CEntityScriptBase>;
#endif
template struct ServiceTable<Handle>;
template struct ServiceTable<CScriptThing>;
static void __fastcall releaseStorage(void* data)
{
    assert(data==farmer);
    typedef void* (__fastcall *Delete)(void*,void*,unsigned int);
    Delete destroy=reinterpret_cast<Delete>((*static_cast<void***>(data))[0]);
    assert(destroy(data,0,0)==data);
    ::operator delete(data);
    ++retained;
}

struct FarmProbe{
    static void run(){
        CCountedPointer<CEntityScriptBase> subject=Farmer::Alloc(*parent,0,*hero);
        assert(subject.Data && subject.Info && subject.Info->RefCount==1);
        farmer=static_cast<Farmer*>(subject.Data);
        assert(subject.Data->GetParentScript()==parent);
        me=reinterpret_cast<CScriptThing*>(reinterpret_cast<char*>(farmer)+8);
        subject.Data->Main();
        if(cases&1)subject.Info->DeleteFunc=releaseStorage;
    }
    static void init(){parent->CS_IntroDone=!intro;parent->CS_OutroBegin=!steps;parent->WhisperOrFarmerHit=false;}
    static void frame(){
        if(frames>=intro)parent->CS_IntroDone=true;
        if(active==1 && !paused && ++cycles==steps)parent->CS_OutroBegin=true;
    }
    static bool hit(){return parent->WhisperOrFarmerHit;}
};
inline CBaseClass::CBaseClass(){++things;}
struct BaseCheck : CBaseObject {};
inline CBaseClass::~CBaseClass(){assert(--things>=0);}
inline CBaseObject::CBaseObject():IntelligentPointer(0){++objects;}
inline CBaseObject::~CBaseObject(){assert(--objects>=0);}
inline void CBaseObject::Validate() const {abort();}
inline CScriptThing::CScriptThing(){}
inline CScriptThing::~CScriptThing(){}
inline bool CScriptThing::IsAlive() const {abort();}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
inline bool CScriptThing::MsgIsHitBy(const CCharString& k) const{
    assert(this==me && !strcmp(text(k),"SCRIPT_NAME_HERO"));return kind==1;
}
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& k) const{
    assert(this==me && !strcmp(text(k),"SCRIPT_NAME_HERO") && kind!=1);return kind>=2;
}
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a,const CCharString& k) const{
    assert(this==me && !strcmp(text(k),"SCRIPT_NAME_HERO") && kind>=2 && a==HERO_ABILITY_HEAL_LIFE_SPELL);return kind==3;
}
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString& k) const{
    assert(this==me && !strcmp(text(k),"SCRIPT_NAME_HERO") && active);
    return active==2 ? talk>=2 && elapsed==talk-1 : talk==1 && cycles==1;
}
inline bool Handle::IsValid() const {return valid;}
inline void Handle::Release(){assert(valid && this==actor);valid=false;++closed;}
inline void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
inline bool Handle::IsPerformingScriptTask() const {assert(this==actor && paused);if(!remaining)return false;--remaining;return true;}
inline CScriptThing Handle::GetScriptThing() const{assert(this==actor && valid);return CScriptThing();}
inline void Handle::Speak(const CScriptThing& t,const char* key,ETextGroupSelectionMethod m,bool a,bool b,bool c){
    assert(this==actor && &t==hero && !strcmp(key,"TEXT_QST_035_FARMER_CHAT") && !m && !a && b && !c && paused && alive);
    ++spoken;remaining=wait;
}
inline void Handle::PlayAnimation(const CCharString& k,bool a,bool b,bool c,bool d,bool e,bool f,bool g){
    const char* names[]={"ST_OPINION_DISAPPROVAL_POINTING_AWAY_GET_OUT","ST_OPINION_DISAPPROVAL_SHAKE_FIST","ST_OPINION_DISAPPROVAL_DISMISSING_HAND_SWIPE"};
    int i=0;while(i<3 && strcmp(text(k),names[i]))++i;
    assert(i<3 && this==actor && !a && !b && !c && d && e==NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations && !f && !g);
    assert(active==2 && elapsed==2);seen|=1<<i;++animation;
}
inline bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& t,const CScriptThing& who,float n){
    assert(&t==hero && &who==me && n==5.5f);return nearby && cycles==1;
}
inline bool CEntityScriptBase::IsActiveThreadTerminating() const {assert(this==farmer);return poll();}


namespace {
void FABLE_FASTCALL step(Game* g,void*){
    assert(g==&game && ++frames<64);
    if(active==2)++elapsed;
    FarmProbe::frame();
}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*){assert(g==&game);return hero;}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing& t,Handle& h,EScriptAIPriority p){
    assert(g==&game && p==SCRIPT_AI_PRIORITY_HIGHEST && &t==me && !valid);
    if(starts++<delay)return false;
    actor=&h;return valid=true;
}
void FABLE_FASTCALL removeMarker(Game* g,void*,const CScriptThing& t){assert(g==&game && &t==me && valid && !removed++);}
void FABLE_FASTCALL faction(Game* g,void*,const CScriptThing& t,const CCharString& key){
    assert(g==&game && &t==me && !strcmp(text(key),"FACTION_HERO"));++factions;
}
static int releasedMovies;
static Movie* activeMovie;
static void FABLE_FASTCALL dropMovie(void* p) {
    assert(!paused && p==activeMovie && releasedMovies<clips);
    ++releasedMovies;
}
void FABLE_FASTCALL begin(Game* g,void*,const CCharString& key,Movie& movie) {
    assert(g==&game && !*text(key) && !movie.PImp.Data && !movie.PImp.Info);
    ++clips;
    activeMovie=&movie;
    movie.PImp.Data=activeMovie;
    movie.PImp.Info=new CCPPointerInfo(1,dropMovie,activeMovie);
}
void FABLE_FASTCALL freeze(Game* g,void*,bool b){assert(g==&game && int(b)!=paused);paused=b;}
float FABLE_FASTCALL health(Game* g,void*,const CScriptThing&){assert(g==&game && paused);return alive?1.f:0.f;}
void FABLE_FASTCALL face(Game* g,void*,const CScriptThing& t,const CScriptThing& target,bool b){
    assert(g==&game && &t==me && &target==hero && !b && !facing++);
}
long FABLE_FASTCALL acquire(Game* g,void*){assert(g==&game && active<2);if (!parentTimer) { parentTimer=true; return 7; } return active++;}
void FABLE_FASTCALL release(Game* g,void*,long id){assert(g==&game && parentTimer);if (id==7){assert(!active);parentTimer=false;} else assert(--active==id);}
long FABLE_FASTCALL get(Game* g,void*,long id){assert(g==&game && id>=0 && id<active);return id?2-elapsed:reset;}
void FABLE_FASTCALL set(Game* g,void*,long id,long time){
    assert(g==&game && active==2);
    if(id){assert(time==2 && !quick++);}else{assert(time==15 && animation);reset=time;}
}
long FABLE_FASTCALL open(Game* g,void*,const CScriptThing& t,bool a,bool b){assert(g==&game && &t==me && !a && !b && reset==15);return 8;}
void FABLE_FASTCALL add(Game* g,void*,long id,const CScriptThing& t){assert(g==&game && &t==hero && id==8);}
void FABLE_FASTCALL aside(Game* g,void*,long id,const CCharString& key,bool b,const CScriptThing& t,const CScriptThing& h){
    assert(g==&game && id==8 && !b && &t==me && &h==hero && !strcmp(text(key),"TEXT_QST_035_FARMER_ASIDE") && !stopAfter++);
}
int one(int stop){
    cancel=stop;checks=frames=starts=removed=spoken=clips=factions=paused=facing=active=elapsed=remaining=cycles=0;
    releasedMovies=0;animation=reset=quick=closed=stopAfter=0;valid=false;FarmProbe::init();FarmProbe::run();
    assert(!active && !strings && !paused && !objects && things==2);
    assert(releasedMovies==clips);
    if(stop)assert(checks==stop);
    else{
        bool hit=kind==1 || kind==2;
        int quickTalk=steps>0 && nearby;
        assert(removed && starts==delay+1 && closed==1 && !valid && cycles==steps);
        assert(factions==(hit?intro+steps:0) && FarmProbe::hit()==(hit && intro>0));
        assert(facing==quickTalk && quick==quickTalk && elapsed==(quickTalk?(talk==2?1:2):0));
        assert(clips==int((steps && talk==1) || (steps>=2 && nearby && talk>=2)) && spoken==clips*alive);
        assert(animation==(quickTalk && talk<2?1:0) && stopAfter==animation);
        assert(frames==intro+delay+steps+elapsed+spoken*wait);
    }
    ++cases;return checks;
}
}
template<class T> static void require(T p){assert(p!=0);}
int main(){
    require(&CEntityScriptBase::IsActiveThreadTerminating);require(&IsDistanceBetweenThingsUnder);
    require(&Handle::IsValid);require(&Handle::Release);
    {BaseCheck base;CCharString s("");}
#ifndef FABLE_TEST_WITH_ENTITY
    require(&Farmer::GetParentScript);
    require(&CEntityScriptBase::OnPersist);require(&CEntityScriptBase::Init);
    require(&CEntityScriptBase::OnInterrupted);require(&CEntityScriptBase::OnPredicateFail);
#endif
    slots[7]=(void*)step;slots[8]=(void*)start;slots[70]=(void*)getHero;
    slots[87]=(void*)acquire;slots[88]=(void*)release;slots[89]=(void*)set;slots[90]=(void*)get;
    slots[264]=(void*)health;slots[352]=(void*)removeMarker;slots[364]=(void*)open;slots[365]=(void*)add;slots[366]=(void*)aside;
    slots[370]=(void*)begin;slots[379]=(void*)freeze;slots[475]=(void*)face;slots[601]=(void*)faction;
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    { CScriptBase base; }
    require(&Quest::RegisterMain);require(&Quest::Main);
    require(&Quest::Init);require(&Quest::OnPersist);
    assert(sizeof(Quest)==0x68);
    unsigned long data[sizeof(NScript::CQ_SunnyvaleMasterData)/4+1]={0};
    CScriptBase* owner=Quest::Alloc(reinterpret_cast<CScriptDataBase*>(data),*pDSTGame);
    parent=static_cast<Quest*>(owner);
    assert(parent && &parent->Game==pDSTGame && (void*)&parent->MasterScriptData==(void*)data);
    assert(parentTimer && parent->WhisperCommentTimer.TimerIndex==7);
    CScriptThing who;hero=&who;
#ifndef FABLE_TEST_WITH_ENTITY
    { CScriptThing sample(who); }
    created=0;
#endif
    for(kind=0;kind<4;++kind)for(intro=0;intro<3;++intro)for(delay=0;delay<2;++delay)
    for(steps=0;steps<4;++steps)for(talk=0;talk<4;++talk)for(wait=0;wait<2;++wait)
    for(nearby=0;nearby<2;++nearby)for(alive=0;alive<2;++alive){
        NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations=alive!=0;
        int n=one(0);for(int j=1;j<=n;++j)one(j);
    }
    assert(seen==7 && retained==cases/2 && parentTimer);
    delete owner;
    assert(!parentTimer);
#ifndef FABLE_TEST_WITH_ENTITY
    assert(created==cases && released==cases);
#endif
    printf("00d9c660_TEST PASS CLandscapeBackgroundPatch_00d9c660_TEST PASS %d farming dialogue and interruption cases\n",cases);return 0;
}
