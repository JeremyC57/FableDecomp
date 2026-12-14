#define FABLE_TEST_RESTART_MARKER_PASS33
#define FABLE_TEST_LINK_SUBJECT
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE
#include "engine/CRGBColour.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#ifdef FABLE_TEST_WITH_MOVIE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#endif
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EMusicSetType.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_OakValeBanditRaidScript.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "engine/CWideScreenMagicPauseEntities.h"


typedef NScript::CQ_OakValeBanditRaidScript Quest;
typedef Quest::CM_RestartMarker Entity;
typedef std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> Cast;

#include "engine/C3DVector.h"
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
struct Thing { void** table; void* data; void* info; };
static Entity* subject;
static unsigned long parent[sizeof(Quest)/4];
static Quest* script=reinterpret_cast<Quest*>(parent);
static void* gameSlots[920];
static void* game=gameSlots;
static void* actorSlots[79];
static Thing hero;
static int ready, nearDad, stop, polls, frames, step, strings, ctors, drops;
static int actorRefs, movieRefs, moviePayload, actorPayload;
static Handle* actor;
static void at(bool ok,int line)
{
    if (!ok) { printf("failure %d, step %d, polls %d, stop %d, ready %d near %d\n",line,step,polls,stop,ready,nearDad); exit(1); }
}
#define check(x) at((x),__LINE__)
static bool same(const CCharString& s,const char* text)
{
    return strcmp(*reinterpret_cast<const char* const*>(&s),text)==0;
}
inline CCharString::CCharString(const char* p,long n):PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(p))) {check(n==-1);++strings;}
inline CCharString::~CCharString(){--strings;}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseObject::CBaseObject():IntelligentPointer(0){++ctors;}
inline CBaseObject::~CBaseObject(){++drops;}
inline void CBaseObject::Validate() const {abort();}

inline bool CEntityScriptBase::IsActiveThreadTerminating() const {check((const void*)this==subject && polls<40);return ++polls==stop;}
inline bool Handle::IsValid() const {check(!PImp.Data && !PImp.Info);return false;}
inline void Handle::Release() {abort();}
inline bool CScriptThing::IsAlive()const{abort();}
inline void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
template<class T> struct ServiceTable:T {virtual ~ServiceTable() {}};
template struct ServiceTable<CScriptThing>;
template struct ServiceTable<Handle>;
template<class T> static void require(T addr){check(addr!=0);}
struct BaseCheck : CBaseObject {};
static void install(void* p,void* payload,void (__fastcall* release)(void*))
{
    void** h=static_cast<void**>(p);
    check(!h[2] && !h[3]);
    CCPPointerInfo* count=new CCPPointerInfo(1,release,payload);
    h[2]=payload;h[3]=count;
}

static Thing* __fastcall getHero(void* g,void*){check(g==&game);return &hero;}

inline bool Handle::IsPerformingScriptTask() const {abort();}
static int created, released;
#ifndef FABLE_TEST_WITH_ENTITY
inline CScriptThing::~CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& source) {check((const void*)&source==&hero);++created;}
inline CEntityScriptBase::~CEntityScriptBase(){check(this==subject);++released;}
inline void CEntityScriptBase::OnPersist(CPersistContext&){abort();}
inline void CEntityScriptBase::Init(){abort();}
inline void CEntityScriptBase::OnInterrupted(){abort();}
inline void CEntityScriptBase::OnPredicateFail(){abort();}
inline CScriptBase* Entity::GetParentScript() const{return &ParentClass;}
inline void Entity::Init(){}
template struct ServiceTable<Entity>;
template struct ServiceTable<CEntityScriptBase>;
#endif
template<> CCountedPointer<CEntityScriptBase>::~CCountedPointer();
static int attempts, populate, cutscenes, assigned, waiting;
static bool paused;
inline Handle& Handle::operator=(const Handle& h) {
    check(this==actor && &h==actor && actor->PImp.Info->RefCount==1 && !assigned++);
    return *this;
}
namespace std {
template<> inline Handle& Cast::operator[](const CCharString& name) {
    check(actor && same(name,"HERO") && !assigned);
    return *actor;
}
}
static void __fastcall frame(void* g,void*) {
    check(g==&game && !paused);
    ++frames;
    if (step==7) {
        check(!script->OpenGates && !script->StopWhistling && movieRefs==1 && actorRefs==1);
    } else if (!script->OpenGates && ++waiting==ready) script->OpenGates=true;
}
static void __fastcall dropActor(void* p){check(p==&actorPayload && ((step==7 && movieRefs==1) || (!step && !movieRefs)));++actorRefs;}
static void __fastcall dropMovie(void* p){check(p==&moviePayload && step++==6 && !paused);++movieRefs;}
static bool __fastcall begin(void* g,void*,Thing* t,Handle* h,int priority) {
    check(g==&game && t==&hero && priority==4 && !step && !script->GateClosed);
    if (++attempts<=nearDad) return false;
    actor=h;install(h,&actorPayload,dropActor);return true;
}
static void __fastcall movie(void* g,void*,const CCharString& name,Movie* h) {
    check(g==&game && same(name,"") && step++==0 && assigned==1);
    install(h,&moviePayload,dropMovie);
}
static void __fastcall pauseAll(void* g,void*,bool pause) {
    check(g==&game && pause!=paused && step++==(pause?1:5)); paused=pause;
}
static bool __fastcall fadeOut(void* g,void*,float a,float b,CRGBColour color) {
    check(g==&game && a==1 && b==1 && color.IntValue==0xff000000 && step++==2 && paused);
    return true;
}
static void __fastcall pauseTime(void* g,void*,float a){check(g==&game && a==1 && step++==3);}
static void __fastcall fadeIn(void* g,void*){check(g==&game && step++==4);}
inline bool Quest::PopulateLevel(){check(this==script && step==5 && paused);return populate!=0;}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString& label,Cast&,std::map<CCharString,bool>* flags,
    std::map<CCharString,CCharString>* args,bool skip,bool load)
{
    check(step==5 && paused && !flags && !args && !skip && !load && !cutscenes++);
    check(same(label,populate?"CS_BANDITRAID_GATEOPEN":"CS_BANDITRAID_GATEOPEN_NONE"));
}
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




static int retained;
static void __fastcall releaseStorage(void* data)
{
    check(data==subject);
    typedef void* (__fastcall *DeletingDestructor)(void*,void*,unsigned int);
    DeletingDestructor destroy=reinterpret_cast<DeletingDestructor>((*static_cast<void***>(data))[0]);
    check(destroy(data,0,0)==data);
    ::operator delete(data);
    ++retained;
}
int main()
{
#ifndef FABLE_TEST_WITH_ENTITY
    require(&CEntityScriptBase::OnPersist);require(&CEntityScriptBase::Init);
    require(&CEntityScriptBase::OnInterrupted);require(&CEntityScriptBase::OnPredicateFail);
    require(&Entity::GetParentScript);
    { CScriptThing other(*reinterpret_cast<const CScriptThing*>(&hero)); }
    created=0;
#endif
    require(&CEntityScriptBase::IsActiveThreadTerminating);require(&Quest::PopulateLevel);
    require(&RunCutsceneMacro);require(&Cast::operator[]);require(&Handle::operator=);
    require(&Handle::Release);require(&Handle::IsValid);
    {BaseCheck base; CCharString name("HERO");check(same(name,"HERO"));
#ifndef FABLE_TEST_WITH_MOVIE
    Cast empty;check(empty.size()==0);
#endif
    }
    gameSlots[7]=(void*)frame;gameSlots[8]=(void*)begin;gameSlots[70]=(void*)getHero;
    gameSlots[370]=(void*)movie;gameSlots[373]=(void*)fadeOut;gameSlots[374]=(void*)fadeIn;
    gameSlots[376]=(void*)pauseTime;gameSlots[379]=(void*)pauseAll;
    int cases=0;
    for (populate=0;populate<2;++populate) for(ready=0;ready<8;++ready) for(nearDad=0;nearDad<8;++nearDad)
    for(stop=1;stop<=ready+nearDad+5;++stop){
        parent[16]=reinterpret_cast<unsigned long>(&game);
        script->OpenGates=!ready;script->GateClosed=script->StopWhistling=true;
        attempts=waiting=cutscenes=polls=frames=step=strings=ctors=drops=actorRefs=movieRefs=assigned=0;
        actor=0;
        {
            CCountedPointer<CEntityScriptBase> entity=Entity::Alloc(*script,0,*reinterpret_cast<const CScriptThing*>(&hero));
            check(entity.Data && entity.Info && entity.Info->RefCount==1);
            subject=static_cast<Entity*>(entity.Data);
            check(entity.Data->GetParentScript()==script);
            entity.Data->Init();
            entity.Data->Main();
            // Half the cases use slot zero without its free flag and release storage separately.
            if (cases&1) entity.Info->DeleteFunc=releaseStorage;
        }
#ifndef FABLE_TEST_WITH_ENTITY
        check(created==cases+1 && released==cases+1);
#endif
        bool scripted=stop>2+ready+nearDad;
        bool started=stop>3+ready+nearDad;
        bool done=stop>4+ready+nearDad;
        check(polls==stop && !strings && !paused && drops==ctors);
        check(script->GateClosed==(stop<=ready+2));
        check(script->StopWhistling!=done && script->OpenGates==(!done && stop>ready));
        check(attempts==(scripted?nearDad+1:stop<=ready+2?0:stop-ready-2));
        check(frames==(stop<=ready+1?stop-1:stop<=ready+nearDad+2?stop-2:ready+nearDad+int(done)));
        check(actorRefs==int(scripted) && movieRefs==int(started));
        check(step==(started?7:0) && assigned==int(started) && cutscenes==int(done));
        ++cases;
    }
    check(retained==cases/2);
    printf("00dc0090_TEST PASS %d interruption, fade, gate and cleanup cases\n",cases);
    return 0;
}
