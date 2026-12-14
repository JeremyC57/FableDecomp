#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
struct RaceProbe;
#define private private: friend struct RaceProbe; private
#define protected protected: friend struct RaceProbe; protected
#define FABLE_TEST_RESTART_MARKER_PASS33
#define FABLE_TEST_ORCHARD_QUEST_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR

#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EHeroAbility.h"
#include "engine/EScriptEntityMoveType.h"
#include "engine/EMusicSetType.h"
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#include "engine/fable_script_distance.h"
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN



#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_MAIN
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CScriptGameResourceObjectMovieBase;
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_PrisonRaceScript.h"
#include "engine/CQ_HobbeToothContestScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CTimer.h"
#include "engine/C3DVector.h"
#include "engine/fable_script_cutscene.h"
#include "stlport/fable_map.h"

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

typedef NScript::CQ_PrisonRaceScript Quest;
typedef Quest::CPrisonRaceStartingGuard Guard;
typedef NScript::CQ_SunnyvaleMasterData Master;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
typedef std::map<CCharString,Handle> Cast;
CGameScriptInterfaceBase* pDSTGame;
namespace {
struct Game{void** table;};
void* slots[697];
Game game={slots};
union Script {double align;unsigned char data[sizeof(Quest)];} image;
union Actor {double align;unsigned char data[sizeof(Guard)];} entity;
union Data {double align;unsigned char data[sizeof(Master)];} state;
Quest* parent=reinterpret_cast<Quest*>(image.data);
Guard* guard=reinterpret_cast<Guard*>(entity.data);
Master* master=reinterpret_cast<Master*>(state.data);
CScriptThing *hero,*me;
Handle *role,*star,*entries;
C3DVector home;
int kind,second,race,delay,steps,wait,strings,objects,things,checks,cancel,cases;
int frames,started,attempts,looking,sheathed,clips,scenes,casts,assigned,music,paused,camera;
int asked,active,age,until,resets,targets,cleared,moves,remaining,stopped,released;
bool valid;
const char* text(const CCharString& s){return *reinterpret_cast<const char* const*>(&s);}
bool done(){return music && !active && (stopped || ((kind==0 || kind==3) && asked>0));}
bool poll(){assert(++checks<200);return checks==cancel || (!cancel && done());}
}
struct RaceProbe{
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

        }
    }
    static void FABLE_FASTCALL releaseStorage(void* value) {
        typedef void* (FABLE_FASTCALL *Deleting)(void*,void*,unsigned);
        Deleting dispose=reinterpret_cast<Deleting>((*static_cast<void***>(value))[0]);
        assert(dispose(value,0,0)==value);
        ::operator delete(value);
    }

    static void run(){guard->Guard::Main();}
    static void init(){parent->RaceStarted=false;master->PrisonRaceNumber=race;}
    static bool started(){return parent->RaceStarted;}
};
inline CBaseClass::CBaseClass(){++things;}
inline CBaseClass::~CBaseClass(){assert(--things>=0);}
inline CBaseObject::CBaseObject():IntelligentPointer(0){++objects;}
inline CBaseObject::~CBaseObject(){assert(--objects>=0);}
inline void CBaseObject::Validate() const {abort();}
inline CBaseObject& CBaseObject::operator=(const CBaseObject& from){
    assert(this==entries+assigned && &from==(assigned?role:star));++assigned;return *this;
}
inline CScriptThing::CScriptThing(){}
#ifndef FABLE_TEST_WITH_ENTITY_COPY
inline CScriptThing::CScriptThing(const CScriptThing& value) { assert(&value==hero); }
#endif
inline CScriptThing::~CScriptThing(){}
inline bool CScriptThing::IsAlive() const {abort();}
inline C3DVector CScriptThing::GetHomePos() const{assert(this==me && cleared);return home;}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
inline bool CScriptThing::MsgIsHitBy(const CCharString& k) const{
    assert(this==me && !strcmp(text(k),"SCRIPT_NAME_HERO"));++asked;
    return active?age==3 && second==1:kind==1;
}
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& k) const{
    assert(this==me && !strcmp(text(k),"SCRIPT_NAME_HERO"));return active?age==3 && second>=2:kind>=2;
}
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a,const CCharString& k) const{
    assert(this==me && !strcmp(text(k),"SCRIPT_NAME_HERO") && a==HERO_ABILITY_HEAL_LIFE_SPELL);
    return (active?second:kind)==3;
}
inline bool Handle::IsValid() const {return valid;}
inline void Handle::Release(){assert(valid && this==role);valid=false;++released;}
inline void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
inline bool Handle::IsPerformingScriptTask() const {assert(this==role);if(!remaining)return false;--remaining;return true;}
inline CScriptThing Handle::GetScriptThing() const{assert(this==role && valid);return CScriptThing();}
inline void Handle::MoveToPosition(const C3DVector&,float f,EScriptEntityMoveType type,bool a,bool b){
    assert(type==ENTITY_MOVE_RUN && !f && !a && b && !remaining && this==role && ++moves<=steps);remaining=wait;
}
inline bool FABLE_FASTCALL IsDistanceFromThingToPositionOver(const CScriptThing&,const C3DVector&,float n){
    assert(n==2.f && active && cleared);return moves<steps;
}
#ifndef FABLE_TEST_WITH_CAST
template<> inline Cast::map():_M_t(std::less<CCharString>(),std::allocator<Cast::value_type>()){}
template<> inline Cast::~map(){}
#endif
template<> inline Handle& Cast::operator[](const CCharString& k){
    assert(casts<2 && !strcmp(text(k),casts?"GUARD":"HERO"));return entries[casts++];
}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString& name,Cast&,std::map<CCharString,bool>* b,std::map<CCharString,CCharString>* c,bool e,bool f){
    assert(!b && !c && !e && paused && assigned==2 && casts==2 && camera==int(f));
    const char* key=scenes?"CS_PRISON_RACE_INTRO_END":race>=1?"CS_PRISON_RACE_INTRO_SHORT":"CS_PRISON_RACE_INTRO";
    assert(!strcmp(text(name),key) && f==!scenes && ++scenes<=2);
}
#ifndef FABLE_TEST_WITH_RACE_THREAD
inline bool CEntityScriptBase::IsActiveThreadTerminating() const {assert(this==guard);return poll();}
#else
namespace {
unsigned char process[64];
void* methods[6];
CScriptBase* FABLE_FASTCALL getParent(Guard* e,void*){assert(e==guard);process[5]=poll();return parent;}
}
#endif
namespace {
void FABLE_FASTCALL step(Game* g,void*){assert(g==&game && ++frames<120);if(active)++age;}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*){assert(g==&game);return hero;}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing& t,Handle& h,EScriptAIPriority p){
    assert(g==&game && p==SCRIPT_AI_PRIORITY_HIGHEST);
    if(&t==hero){assert(sheathed && valid);star=&h;return true;}
    assert(&t==me && !valid);if(attempts++<delay)return false;
    attempts=0;role=&h;++started;return valid=true;
}
void FABLE_FASTCALL look(Game* g,void*,const CScriptThing& t){assert(g==&game && &t==me && !looking++);}
void FABLE_FASTCALL sheathe(Game* g,void*,const CScriptThing& t,bool b){assert(g==&game && &t==me && !b && looking && !sheathed++);}
void FABLE_FASTCALL begin(Game* g,void*,const CCharString& key,Movie&){assert(g==&game && !*text(key) && !clips++);}
void FABLE_FASTCALL freeze(Game* g,void*,bool b){assert(g==&game && int(b)!=paused);paused=b;}
void FABLE_FASTCALL fix(Game* g,void*,bool b){assert(g==&game && int(b)!=camera && paused);camera=b;}
void FABLE_FASTCALL play(Game* g,void*,EMusicSetType type,bool a,bool b){
    assert(g==&game && type==MUSIC_SET_ARENA_FIGHT && !a && !b && RaceProbe::started() && scenes==2 && !music++);
}
void FABLE_FASTCALL target(Game* g,void*,const CScriptThing& t,const CScriptThing& other){
    assert(g==&game && &t==me && &other==hero && !valid && !targets++);
}
void FABLE_FASTCALL clear(Game* g,void*,const CScriptThing& t){assert(g==&game && &t==me && active && age==until && !cleared++);}
bool questTimer;
long FABLE_FASTCALL acquire(Game* g,void*){
    if (!hero) {assert(g==&game && !questTimer);questTimer=true;return 7;}
    assert(g==&game && targets && !active++);return 3;}
void FABLE_FASTCALL release(Game* g,void*,long id){
    if(id==7){ assert(g==&game && questTimer); questTimer=false;return; }
    assert(g==&game && id==3 && active--==1 && !stopped++);}
long FABLE_FASTCALL get(Game* g,void*,long id){assert(g==&game && id==3 && active);return until-age;}
void FABLE_FASTCALL set(Game* g,void*,long id,long time){assert(g==&game && id==3 && time==20 && active);++resets;until=age+time;}
int one(int stop){
    cancel=stop;checks=frames=started=attempts=looking=sheathed=clips=scenes=casts=assigned=music=paused=camera=0;
    asked=active=age=until=resets=targets=cleared=moves=remaining=stopped=released=0;
    role=star=0;valid=false;RaceProbe::init();RaceProbe::run();
    assert(!active && !strings && !paused && objects==0 && things==2);
    if(stop)assert(checks==stop);
    else{
        bool hit=kind==1 || kind==2;
        int extra=(second==1 || second==2)?3:0;
        assert(music && !camera && valid && clips==1 && started==1+int(hit));
        assert(targets==int(hit) && cleared==targets && stopped==targets && released==targets);
        assert(moves==(hit?steps:0) && resets==(hit?1+(extra!=0):0) && asked==(hit?21+extra:1));
        assert(frames==delay*started+1+(hit?20+extra+steps*(1+wait):0));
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
template<class T> struct ServiceTable:T {virtual ~ServiceTable() {}};
template struct ServiceTable<Guard>;
template struct ServiceTable<CEntityScriptBase>;
template struct ServiceTable<Handle>;
template struct ServiceTable<CScriptThing>;

int main(){
    { CScriptBase base; }
    require(&Farm::RegisterMain);require(&Farm::Main);
    require(&Farm::Init);require(&Farm::OnPersist);
    require(&CEntityScriptBase::OnPersist);require(&CEntityScriptBase::Init);
    require(&CEntityScriptBase::OnInterrupted);require(&CEntityScriptBase::OnPredicateFail);


    require(&CEntityScriptBase::IsActiveThreadTerminating);require(&IsDistanceFromThingToPositionOver);
    require(&Handle::operator=);require(&Handle::IsValid);require(&Handle::Release);require(&Cast::operator[]);require(&RunCutsceneMacro);
    {CCharString s("");BaseCheck sample;Cast cast;}
    slots[7]=(void*)step;slots[8]=(void*)start;slots[70]=(void*)getHero;
    slots[87]=(void*)acquire;slots[88]=(void*)release;slots[89]=(void*)set;slots[90]=(void*)get;
    slots[370]=(void*)begin;slots[371]=(void*)fix;slots[379]=(void*)freeze;
    slots[451]=(void*)target;slots[452]=(void*)clear;slots[500]=(void*)look;slots[506]=(void*)sheathe;slots[696]=(void*)play;
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<Game**>(entity.data+4)=&game;
    *reinterpret_cast<Quest**>(entity.data+20)=parent;*reinterpret_cast<Master**>(entity.data+24)=master;
#ifdef FABLE_TEST_WITH_RACE_THREAD
    *reinterpret_cast<void***>(entity.data)=methods;methods[3]=(void*)getParent;
    *reinterpret_cast<void**>(image.data+0x2c)=process;
#endif
    // Two aligned, zeroed mapped slots owned by the test cast service.
    unsigned long mapped[2*sizeof(Handle)/sizeof(unsigned long)]={0};
    entries=reinterpret_cast<Handle*>(mapped);
    {
        CScriptBase* owner=Farm::Alloc(reinterpret_cast<CScriptDataBase*>(master),*pDSTGame);
        Farm* farm=static_cast<Farm*>(owner);
        assert(farm && &farm->Game==pDSTGame && &farm->MasterScriptData==master);
        assert(questTimer && farm->WhisperCommentTimer.TimerIndex==7);
        delete owner;
        assert(!questTimer);
    }
    CScriptThing who;hero=&who;
    *reinterpret_cast<Game**>(image.data+0x40)=&game;
#ifndef FABLE_TEST_WITH_ENTITY_COPY
    { CScriptThing copy(who); }
#endif
    RaceProbe::verifyFactory(who);
    assert(destroyed==4096);
    me=new(entity.data+8) CScriptThing;
    for(kind=0;kind<4;++kind)for(second=0;second<4;++second)for(race=-1;race<=2;++race)
    for(delay=0;delay<3;++delay)for(steps=0;steps<3;++steps)for(wait=0;wait<2;++wait){
        int n=one(0);for(int j=1;j<n;++j)one(j);
    }
    me->~CScriptThing();printf("00ddc500_TEST PASS %d race, timer and movement cases, 4096 factory and deletion checks\n",cases);return 0;
}
