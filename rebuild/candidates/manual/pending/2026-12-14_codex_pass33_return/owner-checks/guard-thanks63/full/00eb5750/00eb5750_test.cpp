#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_GHOST_GUARD_FACTORY_PASS33
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
struct GhostProbe;
#define private private: friend struct GhostProbe; private
#define protected protected: friend struct GhostProbe; protected
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISGHOST

#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_AwakeningTheOracleScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#include "engine/CIsThingAlive.h"


#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_MAIN_PASS32
#include "engine/C3DVector.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/CV_MurderTwistFinalScript.h"
#undef private
#undef protected
typedef NScript::CV_MurderTwistFinalScript Twist;
typedef Twist::CMurderTwistAssassinGuard Guard;

#ifndef FABLE_TEST_GHOST_SCRIPT_OWNERS
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CScriptThing::CScriptThing() {}
CScriptThing::CScriptThing(const CScriptThing& other):CBaseClass(other),PImp(other.PImp) {}
CEntityScriptBase::~CEntityScriptBase() {}
#endif
CBaseObject::CBaseObject():IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const { abort(); }
typedef CScriptGameResourceObjectScriptedThingBase Handle;
#ifndef FABLE_TEST_WITH_SCRIPTED_HANDLE
Handle::CScriptGameResourceObjectScriptedThingBase() {}
#endif

static struct GuardRun {
    int frames, polls, stop, failures, starts, trusts, asks, thanks, attacks, releases, predicates;
    bool valid, trust;
} run;
static Guard* subject;
static Handle* handle;
static CScriptThing* actor;
static Twist* twist;
static CCPPointerInfo actorRefs(8,0,0);
typedef CScriptGameResourceObjectMovieBase Movie;
static struct Events {
    unsigned cases, checks, stop, frames, left, wait, line, movies, spoken;
    int kind; unsigned drops;
    bool asking, known, direct, talk, enflamed, healthy, paused;
} ev;
static char pool[32][128];
static unsigned used;
static unsigned movieStarts, movieStops, attacks, attackStep;
static CCPPointerInfo* liveMovie;
static int movieToken;
bool Handle::IsValid() const { assert(this==handle); return run.valid; }
void Handle::Release() { assert(this==handle && run.valid); run.valid=false; ++run.releases; }
void Handle::AskHeroQuestion(const CScriptThing&, const char*, const CCharString&, const CCharString&, const CCharString&, bool, bool) { abort(); }
// The ghost must never use the guard's scripted handle.
void Handle::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
void Handle::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
void Handle::MoveToPosition(const C3DVector&, float, EScriptEntityMoveType, bool, bool) { abort(); }
void Handle::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
void Handle::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
void Handle::FollowThing(const CScriptThing&, float, bool) { abort(); }
void Handle::StopFollowingThing(const CScriptThing&) { abort(); }
bool Handle::IsFollowActionRunning(const CScriptThing&) const { abort(); }
void Handle::ClearCommands() { abort(); }
void Handle::WaitWhilePerformingTasks() { abort(); }
CScriptThing Handle::GetScriptThing() const { assert(this==handle && ev.paused); return CScriptThing(); }
void Handle::Speak(const CScriptThing&, unsigned long, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
void Handle::Speak(const CScriptThing& whom,const char* key,
                          ETextGroupSelectionMethod method,bool a,bool b,bool c) {
    assert(this==handle && ev.paused && &whom==actor && ev.healthy);
    assert(method==GROUP_SELECT_NONE && !a && b && !c);
    char expected[128];
    if(ev.asking) {
        unsigned next=ev.line;
        if(!ev.spoken && ev.talk) {
            if(ev.known) sprintf(expected,"TEXT_QST_B07_HENCHMAN_BUSY_GUARD_%u",next>2 ? 1 : next);
            else strcpy(expected,"TEXT_QST_B07_HENCHMAN_BUSY_GUARD_");
        } else {
            if(ev.known && ev.talk) next=(next>2 ? 1 : next)+1;
            sprintf(expected,"TEXT_QST_B07_HENCHMAN_ATTACKED_GUARD_%u",next>2 ? 1 : next);
        }
    } else if(!ev.spoken && ev.talk)
        sprintf(expected,"TEXT_QST_B07_HENCHMAN_THANKS_GUARD_%u",ev.line>2 ? 1 : ev.line);
    else strcpy(expected,"TEXT_QST_B07_HENCHMAN_DOUBLE_CROSSED_GUARD_");
    assert(!strcmp(expected,key)); ++ev.spoken;ev.left=ev.wait;
}
bool Handle::IsPerformingScriptTask() const {
    assert(this==handle && ev.paused);
    if(!ev.left) return false;
    --ev.left;return true;
}
void Handle::Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*) { abort(); }
void Handle::PerformExpression(const CScriptThing&, const CCharString&) { abort(); }
void Handle::PlayAnimation(const CCharString&, bool, bool, bool, bool, bool, bool, bool) { abort(); }
void Handle::PlayCombatAnimation(const CCharString&, bool, bool, bool, bool, bool, bool) { abort(); }
void Handle::PlayLoopingAnimation(const CCharString&, long, bool, bool, bool, bool, bool, bool, bool) { abort(); }
void Handle::ClearAllActions() { abort(); }
void Handle::ClearAllActionsIncludingLoopingAnimations() { abort(); }
void Handle::MoveToAndPickUpGenericBox(CScriptThing&, EScriptEntityMoveType, bool) { abort(); }
void Handle::DropGenericBox() { abort(); }
void Handle::UnsheatheWeapons() { abort(); }

bool Handle::IsFollowingThing() const { abort(); }
void Handle::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
void Handle::Wait(float) { abort(); }
void Handle::Validate() const { abort(); }
void Guard::OnPersist(CPersistContext&) { abort(); }
void Guard::Init() { abort(); }
CScriptBase* Guard::GetParentScript() const { assert(this==subject); return &ParentClass; }
bool Twist::DoesAssassinTrustHero() { assert(this==twist); ++run.trusts; return run.trust; }
#ifndef FABLE_TEST_WITH_THANKS
void Guard::DoSayingThankYouToHero() {
    assert(this==subject); ++run.thanks; ParentClass.AssassinState=Twist::ASSASSIN_STATE_2;
}
#endif
#ifndef FABLE_TEST_WITH_ATTACK
void Guard::AttackHero() { assert(this==subject); ++run.attacks; }
#endif


#define FABLE_TEST_ORCHARD_QUEST_PASS33
#include "engine/CQ_HobbeToothContestScript.h"
typedef NScript::CQ_HobbeToothContestScript Farm;
static int questBases;
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CScriptBase::CScriptBase() { ++questBases; }
CScriptBase::~CScriptBase() { --questBases; }
void CScriptBase::RegisterMain() { abort(); }
void CScriptBase::Init() { abort(); }
void CScriptBase::Main() { abort(); }
void CScriptBase::OnPersist(CPersistContext&) { abort(); }
void Farm::RegisterMain() { abort(); }
void Farm::Init() { abort(); }
void Farm::Main() { abort(); }
void Farm::OnPersist(CPersistContext&) { abort(); }

#include "engine/fable_script_text.h"
#include "engine/fable_script_distance.h"
// Reuse the real factory-result cleanup emitted by the optimized subject.
template<> CCountedPointer<CEntityScriptBase>::~CCountedPointer();
namespace {
bool actorAlive=true,actorAsleep;
unsigned aliveCalls,asleepCalls,cloneTests;
void CheckPredicate(const NScript::CPredicateBase& source)
{
    NScript::CPredicateBase* copy=source.Clone();
    assert(copy && copy!=&source);
    for (int state=0; state<4; ++state) {
        actorAlive=(state&1)!=0;
        actorAsleep=(state&2)!=0;
        aliveCalls=asleepCalls=0;
        bool result=(*copy)();
        assert(result==(actorAlive));
        assert(aliveCalls==1 && asleepCalls==0);
        ++cloneTests;
    }
    actorAlive=true;
    actorAsleep=false;
    delete copy;
}
}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif
// Unused script slots are supplied only in the isolated test.
#ifndef FABLE_TEST_WITH_SCRIPT_SLOTS
void CScriptThing::DecrementScriptCounter() { abort(); }
bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
float CScriptThing::GetAngleXY() const { abort(); }
CCharString CScriptThing::GetCurrentMapName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
#endif
CCharString CScriptThing::GetDefName() const { abort(); }
C3DVector CScriptThing::GetFocalPos() const { abort(); }
CCharString CScriptThing::GetHomeMapName() const { abort(); }
C3DVector CScriptThing::GetHomePos() const { abort(); }
const CCharString& CScriptThing::GetName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
CThing* CScriptThing::GetPThing() const { abort(); }
#endif
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
long CScriptThing::GetScriptCounter() { abort(); }
void CScriptThing::IncrementScriptCounter() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsAwareOfHero() const { abort(); }
#endif
bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsDead() const { abort(); }
#endif
bool CScriptThing::IsNull() const { abort(); }
bool CScriptThing::IsOpenDoor() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsSneaking() const { abort(); }
#endif
bool CScriptThing::IsSummonedCreature() const { abort(); }
bool CScriptThing::IsUnconscious() const { abort(); }
bool CScriptThing::IsUsable() const { abort(); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
#endif
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgIsKicked() const { abort(); }
#endif
bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
bool CScriptThing::MsgOpenedChest() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
#endif
bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedFlourish() const { abort(); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
#endif
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
void CScriptThing::SetAsUsable(bool) { abort(); }
#endif
void CScriptThing::SetFriendsWithEverythingFlag(bool yes) {
    assert(this==actor && !yes && attackStep++==6);
}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
#endif
void CScriptThing::UpdateThingAttachment() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }
#endif
#endif

typedef NScript::CQ_AwakeningTheOracleScript Quest;
typedef Quest::CNecropolisGhost Ghost;
typedef std::vector<CScriptThing> Spots;

// The constructor emits the entity table. Unexpected calls are test failures.
void CEntityScriptBase::Init() { abort(); }
void CEntityScriptBase::OnInterrupted() { abort(); }
void CEntityScriptBase::OnPredicateFail() { abort(); }
void CEntityScriptBase::OnPersist(CPersistContext&) { abort(); }
void Ghost::Init() { abort(); }
CScriptBase* Ghost::GetParentScript() const { abort(); }
void Ghost::OnPersist(CPersistContext&) { abort(); }

CGameScriptInterfaceBase* pDSTGame;
namespace {
union ParentImage { double align; unsigned char bytes[sizeof(Quest)]; } parentImage;
union GhostImage { double align; unsigned char bytes[sizeof(Ghost)]; } ghostImage;
Quest* parent=reinterpret_cast<Quest*>(parentImage.bytes);
Ghost* ghost=reinterpret_cast<Ghost*>(ghostImage.bytes);
void* slots[896];
struct Game {void** table;} game={slots};
struct Marker {void** table;} marker;
void* markerMethods[79];
C3DVector position;
int ticks,stopAt,frame,delay,sex,number,active,strings,registered,terminated,reset[2],until[2];
int count,freeIndex,lookups,assigned,readCount,renamed,effects,lines,conversations,people;
int predicates,removes,facing,teleports,checks;
bool nearHero;
char decimal[16],dialogue[90];
CScriptThing* me;
CScriptThing* hero;
const char* text(const CCharString& s) {return *reinterpret_cast<const char* const*>(&s);}
}
#define FABLE_TEST_WITH_SCRIPT_PORTS
struct GhostProbe {
    // ODR-use the exact non-dispatching entry points for the isolated test link.
    static void bind(Ghost& entity, CPersistContext& context, unsigned slot) {
        switch (slot) {
        case 0: entity.CEntityScriptBase::~CEntityScriptBase(); break;
        case 1: entity.CEntityScriptBase::Init(); break;
        case 2: entity.CEntityScriptBase::OnPredicateFail(); break;
        case 3: entity.CEntityScriptBase::OnInterrupted(); break;
        case 4: entity.CEntityScriptBase::OnPersist(context); break;
        case 5: entity.Ghost::Init(); break;
        case 6: entity.Ghost::GetParentScript(); break;
        case 7: entity.Ghost::OnPersist(context); break;
        }
    }
    static void run() {ghost->Ghost::Main();}
    static void prepare(CScriptThing& source) {source.PImp.Info=&actorRefs;}
    static void bindGuard() {
        assert(&subject->ParentClass==twist && !subject->PMasterData);
        actor=&subject->Me;
        handle=&subject->MyEntityHandle;
    }
    static void ask() { subject->DoAskingHeroToTalkToAssassin(); }
    static bool& known() { return subject->HasBeenSpokenTo; }
    static void thanks() { subject->DoSayingThankYouToHero(); }
    static unsigned long& next() { return subject->NextLine; }
    static void guardMain() { subject->Guard::Main(); }
    static void checkFactory(const CScriptThing& target) {
        memcpy(parentImage.bytes+0x40, &pDSTGame, sizeof(pDSTGame));
        for (int index=0;index<128;++index) {
            CCountedPointer<CEntityScriptBase> entity=Ghost::Alloc(*parent,0,target);
            Ghost* created=static_cast<Ghost*>(entity.Data);
            assert(created && &created->ParentClass==parent && !created->PMasterData);
            assert(entity.Info && entity.Info->RefCount==1);
        }
    }
    static void point(CScriptThing* target) {target->PImp.Data=reinterpret_cast<CScriptThing*>(&marker);}
    static long grave() {return ghost->MyGraveNumber;}
    static bool predicate(const NScript::CPredicateBase& p) {return p();}
};
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
#endif
bool CScriptThing::IsAlive() const { ++aliveCalls; return actorAlive; }
const C3DVector& CScriptThing::GetPos() const {assert(this==me);return position;}
CCharString::CCharString(const char* name,long length):PStringData(0) {
    assert(name && length==-1); ++strings; *reinterpret_cast<const char**>(this)=name;
}
CCharString::CCharString(const CCharString& other):PStringData(0) {
    *reinterpret_cast<const char**>(this)=text(other); ++strings;
}
CCharString::~CCharString() {assert(--strings>=0);}
bool CCharString::operator!=(const char* s) const {return strcmp(text(*this),s)!=0;}
CCharString CScriptThing::GetDataString() const {
    if(this==actor) return CCharString("_GUARD_");
    assert(!PImp.IsNull() && count>0);
    ++readCount;
    return CCharString(assigned==freeIndex?"Available":"SpotTaken");
}
CCharString FABLE_FASTCALL GFIntToCharString(long n) {
    if(ev.direct) {
        assert(used<32 && n>=0 && n<3);
        sprintf(pool[used],"%ld",n);return CCharString(pool[used++]);
    }
    assert(n==number);sprintf(decimal,"%ld",n);return CCharString(decimal);
}
CCharString FABLE_FASTCALL operator+(const char* prefix,const CCharString& suffix) {
    if(ev.direct) {
        assert(used<32 && strlen(prefix)+strlen(text(suffix))<128);
        sprintf(pool[used],"%s%s",prefix,text(suffix));
        return CCharString(pool[used++]);
    }
    assert(!strcmp(prefix,sex==1?"TEXT_QST_B03_GHOST_MALE_NEAR_GRAVE":"TEXT_QST_B03_GHOST_NEAR_GRAVE"));
    assert(!strcmp(text(suffix),decimal));sprintf(dialogue,"%s%s",prefix,text(suffix));return CCharString(dialogue);
}
CCharString::operator const char*() const {return text(*this);}
CCharString FABLE_FASTCALL operator+(const CCharString& a,const CCharString& b) {
    return text(a)+b;
}
bool Twist::HasHeroEnflamedEntity(const CScriptThing& who) {
    assert(this==twist && &who==actor); return ev.enflamed;
}
static void source(const CScriptThing* who,const CCharString& key) {
    assert(who==actor && !strcmp(text(key),"SCRIPT_NAME_HERO"));
}
bool CScriptThing::MsgIsTalkedToBy(const CCharString& key) const {
    source(this,key);
    if (!ev.direct) {
        ev.asking=twist->AssassinState==Twist::ASSASSIN_STATE_0 || twist->AssassinState==Twist::ASSASSIN_STATE_1;
        if(ev.asking) {
            // Simulate the other script advancing its state between frames.
            ++run.asks;
            twist->AssassinState=twist->AssassinState==Twist::ASSASSIN_STATE_0 ?
                Twist::ASSASSIN_STATE_1 : Twist::ASSASSIN_STATE_3;
        } else ++run.thanks;
    }
    return ev.talk;
}
bool CScriptThing::MsgIsHitBy(const CCharString& key) const {
    source(this,key);return (!ev.direct && !ev.asking) || ev.kind==1;
}
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& key) const {
    source(this,key);assert(ev.kind!=1);return ev.kind>=2;
}
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a,const CCharString& key) const {
    source(this,key);assert(ev.kind>=2 && a==HERO_ABILITY_HEAL_LIFE_SPELL);return ev.kind==3;
}
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& one,const CScriptThing& two,float d) {
    assert(&one==me && &two==hero && d==15);return nearHero;
}
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& p) {
    if (this==subject) {
        assert(actorRefs.RefCount==10 && !run.predicates++);
        NScript::CPredicateBase* copy=p.Clone();
        assert(copy && copy!=&p && actorRefs.RefCount==11);
        actorAlive=run.trust;
        assert(p()==run.trust && (*copy)()==run.trust);
        actorAlive=true;
        delete copy;
        assert(actorRefs.RefCount==10);
        return;
    }
    assert(this==ghost && !predicates++ && GhostProbe::predicate(p));
    CheckPredicate(p);
}
#ifndef FABLE_TEST_WITH_GHOST_THREAD
bool CEntityScriptBase::IsActiveThreadTerminating() const {
    if (this==subject) {
        assert(actorRefs.RefCount==9);
        if(ev.direct) return ++ev.checks==ev.stop;
        return ++run.polls>=run.stop;
    }
    assert(this==ghost && ++ticks<512);
    return removes || facing || ticks==stopAt;
}
#else
namespace {
unsigned char process[64];
void* entityMethods[7];
CScriptBase* FABLE_FASTCALL getParent(Ghost* entity,void*) {
    assert(entity==ghost && ++ticks<512);
    process[5]=(removes || facing || ticks==stopAt);
    return parent;
}
}
#endif
namespace {
void FABLE_FASTCALL step(Game* g,void*) {assert(g==&game && ++frame<=delay+2);}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*) {assert(g==&game);return hero;}
CScriptThing* FABLE_FASTCALL nearest(Game* g,void*,CScriptThing* out,const CScriptThing&,const CCharString& key) {
    assert(g==&game && !strcmp(text(key),"GhostPos")); ++lookups;
    assigned=active ? (lookups-2<count?lookups-2:count-1) : 0;
    if(active && freeIndex>=0 && assigned>freeIndex) assigned=freeIndex;
    new(out) CScriptThing; GhostProbe::point(out);return out;
}
void FABLE_FASTCALL mark(Marker* m,void*,const CCharString& value) {
    assert(m==&marker && !strcmp(text(value),"SpotTaken") && ++renamed<=2);
}
void FABLE_FASTCALL moveTo(Game* g,void*,const CScriptThing& actor,const CScriptThing&,bool b) {
    assert(g==&game && &actor==me && !b && ++teleports<=2);
}
void FABLE_FASTCALL turn(Game* g,void*,const CScriptThing& actor,const CScriptThing&,bool b) {
    assert(g==&game && &actor==me && !b && !facing++ && teleports==2);
}
void FABLE_FASTCALL dismiss(Game* g,void*,const CScriptThing& actor,bool a,bool b) {
    assert(g==&game && &actor==me && !a && b && !removes++ && teleports==1);
}
long FABLE_FASTCALL allocateTimer(Game* g,void*) {
    assert(g==&game && active<2); ++registered; until[active]=0; return active++;
}
void FABLE_FASTCALL releaseTimer(Game* g,void*,long n) {
    assert(g==&game && --active==n);++terminated;
}
void FABLE_FASTCALL setTimer(Game* g,void*,long n,long amount) {
    assert(g==&game && n>=0 && n<active && amount==(n==0?8:16));until[n]=frame+amount;++reset[n];
}
long FABLE_FASTCALL getTimer(Game* g,void*,long n) {
    assert(g==&game && n>=0 && n<active);return until[n]>frame?until[n]-frame:0;
}
bool FABLE_FASTCALL enabled(Game* g,void*,const CScriptThing&) {
    assert(g==&game && active==2); return frame<=delay;
}
CScriptThing* FABLE_FASTCALL flash(Game* g,void*,CScriptThing* out,const CCharString& name,const C3DVector& p,const CCharString& empty,float n,bool a,bool b) {
    assert(g==&game && !strcmp(text(name),"Ghost_Appear_01") && &p==&position && !*text(empty) && !n && !a && !b);
    ++effects;return new(out) CScriptThing;
}
long FABLE_FASTCALL begin(Game* g,void*,const CScriptThing& actor,bool a,bool b) {
    assert(g==&game && &actor==me && !a && !b);return ++conversations;
}
void FABLE_FASTCALL participant(Game* g,void*,long id,const CScriptThing& who) {
    assert(g==&game && id==conversations && &who==hero);++people;
}
int FABLE_FASTCALL gender(Game* g,void*,const CScriptThing& who) {assert(g==&game && &who==me);return sex;}
void FABLE_FASTCALL say(Game* g,void*,long id,const CCharString& speech,bool b,const CScriptThing& one,const CScriptThing& two) {
    assert(g==&game && id==people && !strcmp(text(speech),dialogue) && !b && &one==me && &two==hero);++lines;
}
int one(int stop) {
    parent->PositionTaken=0;parent->GraveNumbersGivenOut=number-1;
    stopAt=stop;ticks=frame=registered=terminated=reset[0]=reset[1]=0;
    lookups=readCount=renamed=effects=lines=conversations=people=predicates=removes=facing=teleports=0;
    GhostProbe::run();
    assert(!strings && !active && registered==terminated && predicates==1);
    if(!stop) {
        assert(renamed==1+(freeIndex>=0) && teleports==renamed && facing==(freeIndex>=0?1:0) && removes==!facing);
        assert(GhostProbe::grave()==number+facing && parent->PositionTaken==(count>0?1:0));
        assert(lines==(nearHero && number<13?(delay+15)/16:0) && lines==people && lines==conversations);
        assert(reset[0]==(delay+7)/8 && reset[1]==lines && effects==1+reset[0]+lines);
        assert(frame==delay+2 && registered==2);
        assert(readCount==(count==0?0:1+(freeIndex<0?count:freeIndex+1)));
    } else assert(ticks==stop);
    ++checks;
    return ticks;
}
}
template<class T> static void require(T ptr) {assert(ptr!=0);}

static void FABLE_FASTCALL advanceGuard(Game* self,void*) {
    if(ev.direct) { assert(self==&game && ev.paused && ++ev.frames<=8); return; }
    assert(self==&game && ++run.frames<100);
}
static bool FABLE_FASTCALL startGuard(Game* self,void*,const CScriptThing& who,Handle& out,EScriptAIPriority priority) {
    assert(self==&game && &who==actor && &out==handle && priority==SCRIPT_AI_PRIORITY_HIGHEST);
    return run.starts++>=run.failures;
}
void event(unsigned expect) { assert(attackStep++==expect); }
CScriptThing& FABLE_FASTCALL guardHero(Game* self,void*) {
    assert(self==&game);
    if(ev.paused) return *actor;
    ++run.attacks; ++attacks; event(0); return *hero;
}
void FABLE_FASTCALL target(Game* self,void*,const CScriptThing& who,const CScriptThing& other) {
    event(1); assert(self==&game && &who==actor && &other==hero);
}
void FABLE_FASTCALL killable(Game* self,void*,const CScriptThing& who,bool a,bool b) {
    event(2); assert(self==&game && &who==actor && a && b);
}
void FABLE_FASTCALL damageable(Game* self,void*,const CScriptThing& who,bool enable) {
    event(3); assert(self==&game && &who==actor && enable);
}
void FABLE_FASTCALL pushable(Game* self,void*,CScriptThing who,bool enabled) {
    event(4); assert(self==&game && &who!=actor && enabled);
    assert(!memcmp((char*)&who+4,(char*)actor+4,8));
    assert(actorRefs.RefCount==10);
}
void FABLE_FASTCALL movement(Game* self,void*,const CScriptThing& who,bool enable) {
    event(5); assert(self==&game && &who==actor && enable);
    assert(actorRefs.RefCount==9);
}
static float FABLE_FASTCALL guardHealth(Game* self,void*,const CScriptThing& who) {
    assert(self==&game && ev.paused && &who!=actor); return ev.healthy ? 1.0f : 0.0f;
}
static void FABLE_FASTCALL movieDrop(void* payload) {
    assert(payload==&movieToken && !ev.paused && liveMovie && liveMovie->RefCount==0);
    ++ev.drops; ++movieStops; liveMovie=0;
}
static void FABLE_FASTCALL beginMovie(Game* self,void*,const CCharString& key,Movie& movie) {
    assert(self==&game && !ev.paused && !*text(key) && !liveMovie);
    assert(!movie.PImp.Data && !movie.PImp.Info);
    movie.PImp.Data=reinterpret_cast<Movie*>(&movieToken);
    liveMovie=movie.PImp.Info=new CCPPointerInfo(1,movieDrop,&movieToken);
    ++ev.movies; ++movieStarts;
}
static void FABLE_FASTCALL pauseMovie(Game* self,void*,bool paused) {
    assert(self==&game && liveMovie && liveMovie->RefCount==1 && ev.paused!=paused); ev.paused=paused;
}
static void checkGuards() {
    slots[70]=(void*)guardHero;
    slots[264]=(void*)guardHealth;
    slots[370]=(void*)beginMovie;
    slots[379]=(void*)pauseMovie;
    slots[451]=(void*)target;
    slots[516]=(void*)damageable;
    slots[517]=(void*)killable;
    slots[529]=(void*)movement;
    slots[844]=(void*)pushable;
    slots[7]=(void*)advanceGuard;
    slots[8]=(void*)startGuard;
    union TwistImage {double align; unsigned char bytes[sizeof(Twist)];} image={0};
    twist=reinterpret_cast<Twist*>(image.bytes);
    memcpy(image.bytes+0x40,&pDSTGame,sizeof(pDSTGame));
    {
        CScriptThing source;
        GhostProbe::prepare(source);
        CCountedPointer<CEntityScriptBase> result=Guard::Alloc(*twist,0,source);
        subject=static_cast<Guard*>(result.Get());
        assert(subject && actorRefs.RefCount==9);
        GhostProbe::bindGuard();
        assert(subject->GetParentScript()==twist);
        for (int state=0;state<4;++state)
        for (int flags=0;flags<4;++flags)
        for (int retries=0;retries<8;++retries)
        for (int stop=1;stop<=48;++stop) {
            memset(&run,0,sizeof run); attackStep=0;
            run.valid=(flags&2)!=0;
            run.trust=(flags&1)!=0;
            run.failures=retries;
            run.stop=stop;
            twist->AssassinState=static_cast<Twist::EAssassinState>(state);
            GhostProbe::guardMain();
            assert(run.predicates==1 && actorRefs.RefCount==9 && !liveMovie && !strings);
            assert(run.releases==((flags&2) && stop>1));
            int remaining=stop-retries;
            int asks=state<2?2-state:0;
            int thanks=state==2?0:1;
            int afterTalk=remaining-2*asks;
            assert(run.starts==(stop<=retries+1?stop-1:retries+1));
            assert(run.trusts==(remaining>2));
            assert(run.asks==((asks>=1 && remaining>4)+(asks==2 && remaining>6)));
            assert(run.thanks==(thanks && afterTalk>4));
#ifdef FABLE_TEST_WITH_THANKS
            assert(run.polls==stop+(thanks && afterTalk==5));
            assert(run.attacks==(afterTalk>5+2*thanks));
#else
            assert(run.polls==stop && run.attacks==(afterTalk>5+thanks));
#endif
#ifdef FABLE_TEST_WITH_ATTACK
            assert(attackStep==7*run.attacks);
#endif
        }
        unsigned askCases=0;
        for(unsigned flags=0;flags<64;++flags) for(unsigned n=0;n<5;++n)
        for(unsigned wait=0;wait<5;++wait) for(unsigned stop=1;stop<=14;++stop) {
            memset(&ev,0,sizeof ev); used=0;
            ev.direct=ev.asking=true; ev.known=!!(flags&32);
            ev.kind=flags&3; ev.talk=!!(flags&4); ev.enflamed=!!(flags&8); ev.healthy=!!(flags&16);
            ev.line=n; ev.wait=wait; ev.stop=stop;
            GhostProbe::next()=n; GhostProbe::known()=ev.known;
            twist->AssassinState=Twist::ASSASSIN_STATE_1;
            GhostProbe::ask();
            unsigned waits=ev.healthy ? wait+1 : 0;
            unsigned first=ev.talk ? 2+waits : 0;
            bool hit=(ev.kind==1 || ev.kind==2) && !ev.enflamed;
            unsigned total=first+(hit ? 1+waits : 0);
            unsigned starts=(ev.talk && stop>1)+(hit && stop>first+1);
            unsigned talks=(ev.talk && stop>2)+(hit && stop>first+1);
            unsigned next=n;
            if(ev.talk && ev.known && stop>2) {
                if(next>2) next=1;
                if(stop>first) ++next;
            }
            if(hit && stop>first+1) {
                if(next>2) next=1;
                if(stop>total) ++next;
            }
            unsigned frames=0;
            if(ev.healthy && ev.talk && stop>2) frames=stop-2<wait?stop-2:wait;
            if(ev.healthy && hit && stop>first+1) frames+=stop-first-1<wait?stop-first-1:wait;
            assert(ev.checks==(stop<total ? stop : total) && ev.frames==frames);
            assert(!liveMovie && !ev.paused && !strings && actorRefs.RefCount==9 && ev.drops==ev.movies);
            assert(ev.movies==starts && ev.spoken==(ev.healthy ? talks : 0));
            assert(GhostProbe::next()==next && GhostProbe::known()==(ev.known || (ev.talk && stop>first)));
            assert(twist->AssassinState==Twist::ASSASSIN_STATE_1);
            ++askCases;
        }
        assert(askCases==22400 && movieStarts==movieStops);
        printf("00eb5750_TEST PASS %u dialogue paths with %u counted movie releases including Main\n",askCases,movieStops);
#ifdef FABLE_TEST_WITH_THANKS
        unsigned cases=0;
        for(unsigned flags=0;flags<32;++flags) for(unsigned n=0;n<5;++n)
        for(unsigned wait=0;wait<5;++wait) for(unsigned stop=1;stop<=14;++stop) {
            memset(&ev,0,sizeof ev);ev.direct=true; used=0;
            ev.kind=flags&3;ev.talk=!!(flags&4);ev.enflamed=!!(flags&8);ev.healthy=!!(flags&16);
            ev.line=n;ev.wait=wait;ev.stop=stop;
            unsigned long& line=GhostProbe::next();
            line=n;
            twist->AssassinState=Twist::ASSASSIN_STATE_1;
            GhostProbe::thanks();
            unsigned polls=1+(ev.healthy ? wait+1 : 0);
            bool hit=(ev.kind==1 || ev.kind==2) && !ev.enflamed;
            unsigned beforeHit=ev.talk ? polls : 0;
            unsigned movies=(ev.talk && stop>1)+(hit && stop>beforeHit+1);
            unsigned total=beforeHit+(hit ? polls : 0);
            assert(ev.checks==(stop<total ? stop : total));
            assert(!liveMovie && !ev.paused && !strings && actorRefs.RefCount==9 && ev.drops==ev.movies);
            assert(ev.movies==movies && ev.spoken==(ev.healthy ? movies : 0));
            unsigned next=ev.talk && stop>1 && n>2 ? 1 : n;
            assert(line==next+unsigned(ev.talk && stop>polls));
            assert(twist->AssassinState==(hit && stop>total ? Twist::ASSASSIN_STATE_2 : Twist::ASSASSIN_STATE_1));
            unsigned expectedFrames=0;
            for(unsigned j=0;j<ev.spoken;++j) {
                unsigned framesBeforeStop=stop-1-j*polls;
                expectedFrames+=framesBeforeStop<wait ? framesBeforeStop : wait;
            }
            assert(ev.frames==expectedFrames);
            ++cases;
        }
        assert(movieStarts==movieStops && cases==11200);
        printf("00eb5d50_TEST PASS %u dialogue paths and %u counted movie releases including Main\n",cases,movieStops);
#endif
#ifdef FABLE_TEST_WITH_ATTACK
        printf("00eb6200_TEST PASS %u attacks from Main\n",attacks);
#endif
    }
    assert(actorRefs.RefCount==7);
    printf("00eb55d0_TEST PASS 6144 guard paths, release and clone counts\n");
    printf("00e241b0_TEST PASS 6144 complete predicate destructions\n");
}

int main() {
    {CCharString test("probe");}
    require(&GhostProbe::bind);
    require(&CEntityScriptBase::Init);
    require(&CEntityScriptBase::OnInterrupted);
    require(&CEntityScriptBase::OnPredicateFail);
    require(&CEntityScriptBase::OnPersist);
    require(&CEntityScriptBase::SetPredicate);require(&CEntityScriptBase::IsActiveThreadTerminating);
    require(&GFIntToCharString);require(&IsDistanceBetweenThingsUnder);
    require(static_cast<CCharString(FABLE_FASTCALL *)(const char*,const CCharString&)>(&operator+));
    require(static_cast<bool(CCharString::*)(const char*) const>(&CCharString::operator!=));
    slots[7]=(void*)step;slots[70]=(void*)getHero;slots[77]=(void*)nearest;
    slots[87]=(void*)allocateTimer;slots[88]=(void*)releaseTimer;slots[89]=(void*)setTimer;slots[90]=(void*)getTimer;
    slots[100]=(void*)flash;slots[108]=(void*)dismiss;slots[364]=(void*)begin;slots[365]=(void*)participant;
    slots[366]=(void*)say;slots[472]=(void*)moveTo;slots[475]=(void*)turn;slots[513]=(void*)gender;slots[576]=(void*)enabled;
    marker.table=markerMethods;markerMethods[4]=(void*)mark;
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);

    union MasterFixture {double alignment;unsigned char data[sizeof(NScript::CQ_SunnyvaleMasterData)];};
    MasterFixture data = {0};
    NScript::CQ_SunnyvaleMasterData* info = reinterpret_cast<NScript::CQ_SunnyvaleMasterData*>(data.data);
    for(int attempt=0;attempt<256;++attempt) {
        CScriptBase* farm=Farm::Alloc(info,*pDSTGame);
        assert(farm && questBases==1 && active==1 && registered==attempt+1);
        assert(&static_cast<Farm*>(farm)->Game==pDSTGame);
        delete farm;
        assert(!questBases && !active && terminated==registered);
    }
    printf("00d9e190_TEST PASS 256 quest and timer lifetimes\n");
    *reinterpret_cast<Game**>(ghostImage.bytes+4)=&game;
    *reinterpret_cast<Quest**>(ghostImage.bytes+20)=parent;
#ifdef FABLE_TEST_WITH_GHOST_THREAD
    *reinterpret_cast<void***>(ghostImage.bytes)=entityMethods;
    *reinterpret_cast<void**>(parentImage.bytes+0x2c)=process;
    entityMethods[3]=(void*)getParent;
#endif
    me=new(ghostImage.bytes+8) CScriptThing;
    CScriptThing target;hero=&target;
    GhostProbe::checkFactory(target);
    const int delays[]={0,1,8,9,17};
    for(count=0;count<4;++count) {
        Spots* points=new(&parent->DiggingPoints) Spots(count,target);
        for(freeIndex=-1;freeIndex<count;++freeIndex)
        for(int k=0;k<5;++k) for(sex=0;sex<2;++sex)
        for(number=11;number<=13;++number) for(int close=0;close<=1;++close) {
            nearHero=close!=0;delay=delays[k];
            int total=one(0);
            for(int n=1;n<total;++n) one(n);
        }
        points->~Spots();
    }
    me->~CScriptThing();
    printf("00cfbdf0_TEST PASS %d grave, timer and interruption paths\n",checks);
    assert(cloneTests==47920);
    checkGuards();
    printf("predicate clone contexts %u\n",cloneTests);
    return 0;
}
