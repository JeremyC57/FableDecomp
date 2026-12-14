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
struct Probe;
#define private private: friend struct Probe; private
#define protected protected: friend struct Probe; protected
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


#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"

#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#include "engine/CIsThingAlive.h"


#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_MAIN_PASS32
#include "engine/CV_MurderTwistFinalScript.h"

#define FABLE_RETAIL_CISTHINGCONSCIOUS_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_PREDICATE_AND_PRIVATE_PASS25
#include "engine/CIsThingConscious.h"
#include "engine/CPredicate_And.h"
#include "engine/CPersonalScript_EmptyScript.h"
#include "engine/CPersonalScript_GlobalThingsScript.h"
#include "engine/CQ_OpeningGraveyardSecretPassageScript.h"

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
Handle::CScriptGameResourceObjectScriptedThingBase() {}

static struct GuardRun {
    int frames, polls, stop, failures, starts, trusts, asks, thanks, attacks, releases, predicates;
    bool valid, trust;
} run;
static Guard* subject;
static Handle* handle;
static CScriptThing* actor;
static Twist* twist;
static CCPPointerInfo* actorBlock;
bool Handle::IsValid() const { assert(this==handle); return run.valid; }
void Handle::Release() { assert(this==handle && run.valid); run.valid=false; ++run.releases; }
void Handle::AskHeroQuestion(const CScriptThing&, const char*, const CCharString&, const CCharString&, const CCharString&, bool, bool) { abort(); }
// Unexpected script-handle callbacks fail the test.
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
CScriptThing Handle::GetScriptThing() const { abort(); }
void Handle::Speak(const CScriptThing&, unsigned long, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
void Handle::Speak(const CScriptThing&, const char*, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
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
bool Handle::IsPerformingScriptTask() const { abort(); }
bool Handle::IsFollowingThing() const { abort(); }
void Handle::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
void Handle::Wait(float) { abort(); }
void Handle::Validate() const { abort(); }
void Guard::OnPersist(CPersistContext&) { abort(); }
void Guard::Init() { abort(); }
CScriptBase* Guard::GetParentScript() const { assert(this==subject); return &ParentClass; }
bool Twist::DoesAssassinTrustHero() { assert(this==twist); ++run.trusts; return run.trust; }
void Guard::DoAskingHeroToTalkToAssassin() {
    assert(this==subject); ++run.asks;
    ParentClass.AssassinState=ParentClass.AssassinState==Twist::ASSASSIN_STATE_0 ?
        Twist::ASSASSIN_STATE_1 : Twist::ASSASSIN_STATE_3;
}
void Guard::DoSayingThankYouToHero() {
    assert(this==subject); ++run.thanks;
    ParentClass.AssassinState=Twist::ASSASSIN_STATE_2;
}
void Guard::AttackHero() { assert(this==subject); ++run.attacks; }

#include "engine/fable_script_distance.h"
// Reuse the real factory-result cleanup emitted by the optimized subject.
template<> CCountedPointer<CEntityScriptBase>::~CCountedPointer();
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
void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
#endif
void CScriptThing::UpdateThingAttachment() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }
#endif
bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }

#endif
// The constructor emits the entity table. Unexpected calls are test failures.
void CEntityScriptBase::Init() { abort(); }
void CEntityScriptBase::OnInterrupted() { abort(); }
void CEntityScriptBase::OnPredicateFail() { abort(); }
void CEntityScriptBase::OnPersist(CPersistContext&) { abort(); }

typedef NScript::CPersonalScript_EmptyScript Empty;
typedef NScript::CPersonalScript_GlobalThingsScript GlobalThings;
typedef NScript::CQ_OpeningGraveyardSecretPassageScript Passage;
typedef Empty::COpinionMan Opinion;
typedef GlobalThings::CDragonGate Dragon;
typedef Passage::CStartGravekeeperCutsceneMarker Marker;
CScriptBase* Opinion::GetParentScript() const {return &ParentClass;}
CScriptBase* Dragon::GetParentScript() const {return &ParentClass;}
CScriptBase* Marker::GetParentScript() const {return &ParentClass;}
void Opinion::Init() {abort();}
void Marker::Init() {abort();}
void CScriptThing::SetDataString(const CCharString&) {abort();}
CCharString CScriptThing::GetDataString() const {abort();}
const C3DVector& CScriptThing::GetPos() const {abort();}
CGameScriptInterfaceBase* pDSTGame;
namespace {
CCPPointerInfo* guideBlock;
void* slots[655];
struct Game {void** table;} game={slots};
const char* text(const CCharString& s) {return *reinterpret_cast<const char* const*>(&s);}
int strings, ticks, stopAt, frames, ready, seen, toggles, lookups, talked, mode;
int checks, actorCalls, guideCalls, asleepCalls, cloneTests;
bool actorAlive=true, actorAsleep=false, guideAlive=true;
CScriptThing* me;
CScriptThing* hero;
Dragon* dragon;
Marker* marker;
Opinion* opinion;
void FABLE_FASTCALL nextFrame(Game* g,void*) {assert(g==&game && ++frames<100);}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*) {assert(g==&game);return hero;}
void FABLE_FASTCALL setUsable(Game* g,void*,const CScriptThing& t,bool value) {
    assert(g==&game && &t==me && !value && !seen++);
}
void FABLE_FASTCALL cards(Game* g,void*,bool show) {
    assert(g==&game && show==((toggles&1)!=0));
    ++toggles;
}
}
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& first,const CScriptThing& second,float range) {
    assert(&first==hero && &second==me && range==5.0f);
    return ++seen>=ready;
}
bool CScriptThing::IsAlive() const {
    if (PImp.Info==guideBlock) { ++guideCalls;return guideAlive; }
    ++actorCalls;return actorAlive;
}
bool CScriptThing::IsUnconscious() const {assert(PImp.Info!=guideBlock);++asleepCalls;return actorAsleep;}
bool CScriptThing::MsgIsTalkedToBy(const CCharString& s) const {
    assert(this==me && !strcmp(text(s),"SCRIPT_NAME_HERO"));
    return (mode & (1<<(talked++%8)))!=0;
}
CCharString::CCharString(const char* name,long length):PStringData(0) {
    assert(name && length==-1); ++strings; *reinterpret_cast<const char**>(this)=name;
}
CCharString::~CCharString() {assert(--strings>=0);}
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& p) {
    if (this==subject) {
        assert(actorBlock->RefCount==4 && !run.predicates++);
        NScript::CPredicateBase* copy=p.Clone();
        assert(copy && copy!=&p && actorBlock->RefCount==5);
        actorAlive=run.trust;
        assert(p()==run.trust && (*copy)()==run.trust);
        actorAlive=true;
        delete copy;
        assert(actorBlock->RefCount==4);
        return;
    }

    assert((this==opinion || this==dragon || this==marker) && !checks++);
    const bool both=this==opinion;
    const bool needsAwake=this!=dragon;
    assert(guideBlock->RefCount==(both?4u:1u));
    NScript::CPredicateBase* copy=p.Clone();
    assert(copy && copy!=&p && guideBlock->RefCount==(both?5u:1u));
    for (int k=0;k<8;++k) {
        actorAlive=(k&1)!=0; actorAsleep=(k&2)!=0; guideAlive=(k&4)!=0;
        bool first=actorAlive && (!needsAwake || !actorAsleep);
        bool expected=first && (!both || guideAlive);
        actorCalls=guideCalls=asleepCalls=0;
        assert(p()==expected && (*copy)()==expected);
        assert(actorCalls==2 && guideCalls==((first && both)?2:0));
        assert(asleepCalls==((actorAlive && needsAwake)?2:0));
        ++cloneTests;
    }
    actorAlive=guideAlive=true;
    actorAsleep=false;
    delete copy;
    assert(guideBlock->RefCount==(both?4u:1u));
}
bool CEntityScriptBase::IsActiveThreadTerminating() const {
    if (this==subject) { assert(actorBlock->RefCount==3); return ++run.polls>=run.stop; }
    assert((this==opinion || this==dragon || this==marker) && ++ticks<=80);
    return ticks==stopAt;
}
struct Probe {
    static CScriptThing* FABLE_FASTCALL guide(Game* g,void*,CScriptThing* out,const CCharString& name) {
        assert(g==&game && !strcmp(text(name),"HeroGuideDude") && !lookups++);
        new(out) CScriptThing;
        out->PImp.Info=guideBlock;
        ++guideBlock->RefCount;
        return out;
    }
    static void reset(int stop) {
        checks=lookups=ticks=frames=toggles=seen=talked=0;
        stopAt=stop;
    }
    template<class T> static T& parent(unsigned char* bytes) {
        memcpy(bytes+0x40,&pDSTGame,sizeof pDSTGame);
        return *reinterpret_cast<T*>(bytes);
    }
    static void simple(const CScriptThing& source) {
        union A { double align; unsigned char bytes[sizeof(GlobalThings)]; } a={0};
        union B { double align; unsigned char bytes[sizeof(Passage)]; } b={0};
        GlobalThings& things=parent<GlobalThings>(a.bytes);
        Passage& passage=parent<Passage>(b.bytes);
        CCountedPointer<CEntityScriptBase> first=Dragon::Alloc(things,0,source);
        CCountedPointer<CEntityScriptBase> second=Marker::Alloc(passage,0,source);
        dragon=static_cast<Dragon*>(first.Get());
        marker=static_cast<Marker*>(second.Get());
        assert(dragon && &dragon->ParentClass==&things && !dragon->PMasterData);
        assert(marker && &marker->ParentClass==&passage && !marker->PMasterData);
        me=&dragon->Me;
        for (int i=0;i<256;++i) {
            reset(i&1);
            dragon->Dragon::Main();
            assert(checks==1 && ticks==1 && frames==1 && seen==!(i&1));
        }
        me=&marker->Me;
        int runs=0;
        for (ready=1;ready<=32;++ready) for(int stop=0;stop<=ready+1;++stop) {
            reset(stop);
            passage.GravekeeperCutsceneStart=false;
            marker->Marker::Main();
            assert(passage.GravekeeperCutsceneStart==!stop);
            assert(ticks==(stop?stop:ready+1) && checks==1);
            assert(frames==(stop && stop<=ready?stop:ready));
            ++runs;
        }
        printf("00cdf430_TEST PASS 256, 00dc7100_TEST PASS %d\n",runs);
    }
    static void opinions(const CScriptThing& source) {
        union A { double align; unsigned char bytes[sizeof(Empty)]; } a={0};
        Empty& script=parent<Empty>(a.bytes);
        CCountedPointer<CEntityScriptBase> made=Opinion::Alloc(script,0,source);
        opinion=static_cast<Opinion*>(made.Get());
        assert(opinion && &opinion->ParentClass==&script && !opinion->PMasterData);
        assert(&opinion->Game==pDSTGame);
        me=&opinion->Me;
        int total=0;
        for(mode=0;mode<256;++mode) for(int stop=1;stop<=48;++stop) {
            reset(stop);
            opinion->Opinion::Main();
            assert(ticks==stop && checks==1 && lookups==1 && strings==0 && guideBlock->RefCount==1);
            int yields=1, polls=1, queries=0, shows=0;
            while (polls<stop) {
                if (++polls==stop) break;
                while ((mode & (1<<(queries++%8)))==0) {
                    ++yields;
                    if (++polls==stop) break;
                }
                if (polls==stop || ++polls==stop) break;
                ++shows; ++yields;
                if (++polls==stop) break;
                ++yields;
            }
            assert(shows==toggles && yields==frames && queries==talked);
            ++total;
        }
        printf("00ef7800_TEST PASS %d dialogue and cancellation cases, %d predicate contexts\n",total,cloneTests);
    }
    static void prepare(CScriptThing& source) {source.PImp.Info=actorBlock; ++actorBlock->RefCount;}
    static void bindGuard() {
        assert(&subject->ParentClass==twist && !subject->PMasterData);
        actor=&subject->Me;
        handle=&subject->MyEntityHandle;
    }
    static void guardMain() { subject->Guard::Main(); }
};
static void FABLE_FASTCALL advanceGuard(Game* self,void*) {
    assert(self==&game && ++run.frames<100);
}
static bool FABLE_FASTCALL startGuard(Game* self,void*,const CScriptThing& who,Handle& out,EScriptAIPriority priority) {
    assert(self==&game && &who==actor && &out==handle && priority==SCRIPT_AI_PRIORITY_HIGHEST);
    return run.starts++>=run.failures;
}
static void checkGuards() {
    slots[7]=(void*)advanceGuard;
    slots[8]=(void*)startGuard;
    union TwistImage {double align; unsigned char bytes[sizeof(Twist)];} image={0};
    twist=reinterpret_cast<Twist*>(image.bytes);
    memcpy(image.bytes+0x40,&pDSTGame,sizeof(pDSTGame));
    {
        CScriptThing source;
        Probe::prepare(source);
        CCountedPointer<CEntityScriptBase> result=Guard::Alloc(*twist,0,source);
        subject=static_cast<Guard*>(result.Get());
        assert(subject && actorBlock->RefCount==3);
        Probe::bindGuard();
        assert(subject->GetParentScript()==twist);
        for (int state=0;state<4;++state)
        for (int flags=0;flags<4;++flags)
        for (int retries=0;retries<8;++retries)
        for (int stop=1;stop<=48;++stop) {
            memset(&run,0,sizeof run);
            run.valid=(flags&2)!=0;
            run.trust=(flags&1)!=0;
            run.failures=retries;
            run.stop=stop;
            twist->AssassinState=static_cast<Twist::EAssassinState>(state);
            Probe::guardMain();
            assert(run.predicates==1 && run.polls==stop && actorBlock->RefCount==3);
            assert(run.releases==((flags&2) && stop>1));
            int remaining=stop-retries;
            int asks=state<2?2-state:0;
            int thanks=state==2?0:1;
            int afterTalk=remaining-2*asks;
            assert(run.starts==(stop<=retries+1?stop-1:retries+1));
            assert(run.trusts==(remaining>2));
            assert(run.asks==((asks>=1 && remaining>4)+(asks==2 && remaining>6)));
            assert(run.thanks==(thanks && afterTalk>4));
            assert(run.attacks==(afterTalk>5+thanks));
        }
    }
    assert(actorBlock->RefCount==1);
    printf("00eb55d0_TEST PASS 6144 guard paths, release and clone counts\n");
    printf("00e241b0_TEST PASS 6144 complete predicate destructions\n");
}

int main() {
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    slots[7]=(void*)nextFrame;slots[70]=(void*)getHero;slots[72]=(void*)Probe::guide;
    slots[447]=(void*)setUsable;slots[544]=(void*)cards;
    CScriptThing target;
    hero=&target;
    // Exercise reference-count traffic using two live count blocks made by
    // real factories. Each keeper outlives every borrowed reference.
    union Storage { double align; unsigned char bytes[sizeof(GlobalThings)]; } storage={0};
    GlobalThings& owner=Probe::parent<GlobalThings>(storage.bytes);
    CCountedPointer<CEntityScriptBase> guardKeeper=Dragon::Alloc(owner,0,target);
    CCountedPointer<CEntityScriptBase> guideKeeper=Dragon::Alloc(owner,0,target);
    actorBlock=guardKeeper.Info; guideBlock=guideKeeper.Info;
    assert(actorBlock && guideBlock && actorBlock!=guideBlock);
    Probe::simple(target);
    Probe::opinions(target);
    checkGuards();
    printf("00ef7b10_TEST PASS script and clone paths\n");
    return 0;
}
