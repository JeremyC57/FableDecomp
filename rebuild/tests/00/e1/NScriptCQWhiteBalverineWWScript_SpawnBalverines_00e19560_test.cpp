#define FABLE_TEST_FIREHEART_VILLAGER_PASS33
#define FABLE_TEST_ARENA_SCRIPT_BASE_PASS33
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
void* slots[691];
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
inline CBaseClass::CBaseClass(){++things;}
inline CBaseClass::~CBaseClass(){assert(--things>=0);}
inline CBaseObject::CBaseObject():IntelligentPointer(0){++objects;}
inline CBaseObject::~CBaseObject(){assert(--objects>=0);}
inline void CBaseObject::Validate() const {abort();}
#ifndef FABLE_TEST_WITH_ACTOR
inline CScriptThing::CScriptThing() {}
#endif
// Real virtual dispatch for marker.GetPos(). The base novtable test view
// avoids emitting a competing scalar deleting destructor in the fixture.
struct TestActor : CScriptThing {};
FABLE_STATIC_ASSERT(sizeof(TestActor) == sizeof(CScriptThing));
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
        assert(other->Data == payload && other->Info == first);
        assert(first && first->RefCount == 1 && started == directDrops + 1);
        delete other;
        other = 0;
    }
    assert(!first && !second && !payload && !nested);
    assert(started == directDrops && directDrops == nestedDrops);
}
void begin(Movie& handle)
{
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
}
void pause(bool on)
{
    assert(first && first->Data == payload && second && second->Data == nested);
    assert(first->RefCount == (sharing ? 2u : 1u) && second->RefCount == 1);
    if (on) return;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    if (frames != cancel) ++complete;
#else
    if (checks != cancel) ++complete;
#endif
    else ++interrupted;
}
void report()
{
    finish();
    assert(complete && interrupted && started == complete + interrupted);
    assert(singles && singles == shared && started == singles + shared);
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    assert(started == 14592 && interrupted == 2304);
#else
    assert(started == 34816 && interrupted == 3840);
#endif
    printf("movie starts %d single %d shared %d immediate %d nested %d normal %d interrupted %d\n",
           started, singles, shared, directDrops, nestedDrops, complete, interrupted);
}
}
}

#endif
inline CBaseObject& CBaseObject::operator=(const CBaseObject& rhs){assert(this==entry && &rhs==actor);++assignments;return *this;}
struct AssignmentProbe : CBaseObject {
    void check(const CBaseObject& rhs){ CBaseObject::operator=(rhs); }
};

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
    assert(&a==marker && &b==hero && n==10);return (mode&(1<<rounds))!=0;
}
#ifndef FABLE_TEST_WITH_CAST
template<> inline Cast::~map(){}
#endif
template<> inline Handle& Cast::operator[](const CCharString& name){
    assert(!strcmp(text(name),"BALV") && randoms==1);return *entry;
}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString& name,Cast&,std::map<CCharString,bool>* b,std::map<CCharString,CCharString>* c,bool e,bool f){
    assert(!b && !c && !e && f && paused && !scenes++ && assignments==1);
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
    assert(g==&game && rounds<3);
    if(!strcmp(text(name),"MK_WBW_FIRSTSPAWN")){marker=out;assert(primary++==rounds);}
    else{assert(!strcmp(text(name),"MK_WBW_FIRSTSPAWNB") && (mode&(1<<rounds)));++backup;}
    new(out) TestActor;
    if (marker != out) {
        out->PImp.Data = hero;
        out->PImp.Info = new CCPPointerInfo(1,dropMarker,hero);
    }
    return out;
}
CScriptThing* FABLE_FASTCALL choose(Game* g,void*,CScriptThing* out,const CCharString& name){
    assert(g==&game && !strcmp(text(name),"WBWW_SoldierBalverine") && rounds==1 && !randoms++);
    return new(out) TestActor;
}
CScriptThing* FABLE_FASTCALL create(Game* g,void*,CScriptThing* out,const CCharString& kind,const C3DVector&,const CCharString& key,bool b){
    assert(g==&game && !strcmp(text(kind),"CREATURE_BALVERINE_01") && !strcmp(text(key),"WBWW_SoldierBalverine") && !b);
    assert(vulnerable && ++spawned<7);
    if(mode&(1<<rounds)){
        assert(marker->PImp.Data==hero && marker->PImp.Info->RefCount==1 && swaps==backup-1);
    } else assert(!marker->PImp.Data && !marker->PImp.Info);
    return new(out) TestActor;
}
void FABLE_FASTCALL aim(Game* g,void*,const CScriptThing&,const CScriptThing& t){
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
int one(int stop){
    thread[5]=0;cancel=stop;checks=reads=rounds=stages=spawned=targeted=attacks=animated=waiting=frames=0;
    primary=backup=clips=randoms=assignments=scenes=drops=sounds=pauses=camera=swaps=initial=0;
    vulnerable=true;quest->SpawnBalverines();MovieTest::finish();
    assert(!strings && !paused && things==3 && objects==1 && swaps==backup);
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
}
template<class T> static void require(T ptr){assert(ptr!=0);}
int main(){
    slots[7]=(void*)step;slots[8]=(void*)start;slots[70]=(void*)getHero;slots[72]=(void*)lookup;slots[74]=(void*)choose;
    slots[91]=(void*)create;slots[264]=(void*)health;slots[265]=(void*)boost;slots[370]=(void*)begin;
    slots[376]=(void*)wait;slots[379]=(void*)freeze;slots[416]=(void*)reset;slots[451]=(void*)aim;
    slots[460]=(void*)attack;slots[516]=(void*)damage;slots[690]=(void*)sound;
    *reinterpret_cast<Game**>(image.data+0x40)=&game;
    *reinterpret_cast<void**>(image.data+0x2c)=thread;
    require(&IsDistanceBetweenThingsUnder);require(&Cast::operator[]);require(&RunCutsceneMacro);
    require(&CScriptBase::IsActiveThreadTerminating);require(&Handle::IsValid);require(&Handle::Release);
    require(&AssignmentProbe::check);require(&Handle::operator=);require(&CScriptThing::operator=);
    {AssignmentProbe probe; Movie m; Cast cast; CCharString sample("");}
    struct Receiver : Handle {} receiver;entry=&receiver;
    TestActor target;hero=&target;
    boss=new(&quest->WhiteBalverine) TestActor;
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
    MovieTest::report();
    boss->~CScriptThing();printf("00e19560_TEST PASS %d threshold, summon and cancellation cases\n",cases);
    return 0;
}
