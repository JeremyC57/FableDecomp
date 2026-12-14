#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
struct AffairProbe;
#define private private: friend struct AffairProbe; private
#define protected protected: friend struct AffairProbe; protected
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGCONSCIOUS_ORIGINAL_ACCESS
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BARRELMAN_THERESA
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES3
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EScriptEntityMoveType.h"
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#include "engine/fable_script_distance.h"
#undef FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#include "engine/fable_script_animation_defaults.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR

#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CCountedPointer.h"
#undef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/C3DVector.h"
#include "engine/CQ_NewOakValeIntroScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CIsThingConscious.h"
#include "engine/TRetVoid.h"



#include "engine/CQ_ArenaScript.h"
#undef private
#undef protected
#include "engine/CRGBColour.h"
typedef NScript::CQ_ArenaScript Arena;
typedef Arena::CArenaEnemy Enemy;
CGameScriptInterfaceBase* pDSTGame;
namespace {
const char* creatureNames[] = {"CREATURE_EARTH_TROLL_START_STANDING", "CREATURE_ROCK_TROLL_START_STANDING",
    "CREATURE_SCORPION_KING", "CREATURE_HOBBE"};
const char* expectedIcons[] = {"HUD_QUEST_ICON_EARTH_TROLL", "HUD_QUEST_ICON_ROCK_TROLL",
    "HUD_QUEST_ICON_SCORPION_KING"};
Enemy* enemy;
int species,hit,clockValue,icons,awards,sounds,timerSets,factions,targets,arenaChecks;
bool inArena;
struct StringData { const char* value; unsigned long length; unsigned long capacity; unsigned char flags; long refs; };
const char* text(const CCharString& s) {return (*reinterpret_cast<StringData* const*>(&s))->value;}
}
template<> long FABLE_FASTCALL CBasicString<char>::Compare(const char* a, const char* b) { return strcmp(a,b); }
void Enemy::Init() { abort(); }
void Enemy::OnPredicateFail() { abort(); }
CScriptBase* Enemy::GetParentScript() const { return &ParentClass; }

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
        assert(result==(actorAlive && !actorAsleep));
        assert(aliveCalls==1 && asleepCalls==(actorAlive ? 1u : 0u));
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
CCharString CScriptThing::GetDefName() const { assert(inArena); return CCharString(creatureNames[species]); }
C3DVector CScriptThing::GetFocalPos() const { abort(); }
CCharString CScriptThing::GetHomeMapName() const { abort(); }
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
bool CScriptThing::IsUnconscious() const { ++asleepCalls; return actorAsleep; }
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
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString& key) const { assert(inArena && !strcmp(text(key),"SCRIPT_NAME_HERO")); return hit==1; }
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString& key) const { assert(inArena && !strcmp(text(key),"SCRIPT_NAME_HERO")); return hit==0; }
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
void CScriptThing::SetDataString(const CCharString&) { abort(); }
void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
#endif
void CScriptThing::UpdateThingAttachment() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }
#endif
CCharString CScriptThing::GetDataString() const { abort(); }
#endif

void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { abort(); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing&, const char*, const CCharString&, const CCharString&,
                                 const CCharString&, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing&, const CCharString&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString&, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString&, long, bool, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing&, EScriptEntityMoveType, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() { abort(); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Wait(float) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Validate() const { abort(); }

typedef NScript::CQ_NewOakValeIntroScript Quest;
typedef Quest::CNOVI_AffairWoman Woman;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
namespace NGlobalConsole { bool GDefaultToUsingPhysicsInCutsceneAnimations; }
C3DVector CScriptThing::NullCoord;
namespace {
union ParentImage {double align;unsigned char data[sizeof(Quest)];} base;
union EntityImage {double align;unsigned char data[sizeof(Woman)];} entity;
Quest* parent=reinterpret_cast<Quest*>(base.data);
Woman* woman=reinterpret_cast<Woman*>(entity.data);
CScriptThing *hero,*me,*man,*wife,*point;
struct Game {void** methods;};
void* slots[845];
Game game={slots};
C3DVector home,away;
Handle* actor;
int kind,mode,motions,retries,delay,visits;
int things,objects,strings,movies,paused,ticks,stopAt,frames,predicates,attempts,started;
int lookups,actions,commands,turns,deeds,anim,spoke,walking,running,screen,removed;
int controls,waits,movieCount,checks;
bool valid;

void message(const CScriptThing* t,const CCharString& s) {
    assert(t==me && !strcmp(text(s),"SCRIPT_NAME_HERO"));
}
}
#define FABLE_TEST_WITH_SCRIPT_PORTS
struct AffairProbe {
    static void arena(const CScriptThing& source) {
        union ScriptImage {double alignment;unsigned char bytes[sizeof(Arena)];} q={0};
        union Record {double alignment;unsigned char bytes[0xb0];} round={0},wave={0},creatures={0};
        Arena& arena=*reinterpret_cast<Arena*>(q.bytes);
        *reinterpret_cast<Game**>(q.bytes+0x40)=&game;
        // Populate only the ranges this script indexes.
        *reinterpret_cast<void**>(q.bytes+0x98)=round.bytes;
        *reinterpret_cast<void**>(round.bytes+0x2c)=wave.bytes;
        *reinterpret_cast<void**>(wave.bytes+0x2c)=creatures.bytes;
        *reinterpret_cast<long*>(q.bytes+0x100)=77;
        arena.NewCrowdBaseLevel=2;
        CCharString* crowd=new(&arena.CrowdLoopTags[2][3]) CCharString("crowd");
        CCountedPointer<CEntityScriptBase> made=Enemy::Alloc(arena,0,source);
        enemy=static_cast<Enemy*>(made.Get());
        assert(enemy && &enemy->ParentClass==&arena && !enemy->PMasterData);
        assert(&enemy->Game==reinterpret_cast<CGameScriptInterfaceBase*>(&game));
        me=&enemy->Me;
        inArena=true;
        for(species=0;species<4;++species) {
            CCharString* match=new(creatures.bytes+0x98) CCharString(creatureNames[species]);
            CCharString* middle=new(creatures.bytes+0x60) CCharString("OTHER");
            CCharString* first=new(creatures.bytes+0x28) CCharString(creatureNames[species]);
            for(int count=0;count<=3;++count)for(hit=0;hit<8;++hit)for(clockValue=-1;clockValue<=10;++clockValue) {
                *reinterpret_cast<long*>(wave.bytes+0x28)=count;
                int bound=1;
                for(int cutoff=0;cutoff<=bound;++cutoff) {
                    ticks=frames=predicates=icons=sounds=timerSets=factions=targets=0;
                    arena.NewCrowdPoints=23;
                    enemy->HealthBarIndex=-1;
                    stopAt=cutoff;
                    enemy->Enemy::Main();
                    assert(strings==4 && predicates==1 && ticks<32);
                    if(cutoff) assert(ticks==cutoff);
                    else {
                        bound=ticks;
                        int reward=(hit==0 && clockValue<=0)?5:(hit==1 && clockValue<=8)?7:(hit==2 || hit==3)?1:0;
                        assert(icons==(species<3) && enemy->BigCreature==(species<3));
                        assert(enemy->HealthBarIndex==(species<3?37:-1));
                        assert(enemy->MyCreatureType==(count==3?2:0));
                        assert(arena.NewCrowdPoints==23+reward && sounds==(reward>1) && timerSets==sounds);
                        assert(targets==(hit==2 || hit==3 || hit==5 || hit==6));
                        assert(frames==2 && factions==1);
                    }
                    ++arenaChecks;
                }
            }
            first->~CCharString(); middle->~CCharString(); match->~CCharString();
        }
        crowd->~CCharString();
        inArena=false;
        assert(!strings);
    }

    static void factory(const CScriptThing& source) {
        *reinterpret_cast<Game**>(base.data+0x40)=&game;
        CCountedPointer<CEntityScriptBase> result=Woman::Alloc(*parent,0,source);
        Woman* created=static_cast<Woman*>(result.Get());
        assert(created && &created->ParentClass==parent && !created->PMasterData);
        assert(&created->Game==reinterpret_cast<CGameScriptInterfaceBase*>(&game));
        assert(created->Me.PImp.IsNull());
    }
    static void prime(){parent->TalkingToWoman=true;}
    static void run(){woman->Woman::Main();}
    static void init(){parent->TalkingToWoman=false;parent->ReceiveKiss=(mode&2)!=0;parent->ReceiveHug=(mode&4)!=0;}
    static bool talking(){return parent->TalkingToWoman;}
    static void finished(){assert(!parent->TalkingToWoman && !parent->ReceiveKiss && !parent->ReceiveHug);}
};
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
#else
// The real copy constructor uses the implicit CBaseClass copy. It does not call the default constructor.
#endif
CBaseObject::CBaseObject():IntelligentPointer(0){++objects;}
// The production Movie dtor always passes through the root service.
CBaseObject* activeMovie;
CBaseObject::~CBaseObject(){
    if (this==activeMovie) {
        assert(movies==1 && !paused);
        --movies;
        activeMovie=0;
    }
    assert(--objects>=0);
}
void CBaseObject::Validate() const {abort();}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
#endif
bool CScriptThing::IsAlive() const { ++aliveCalls; return actorAlive; }
C3DVector CScriptThing::GetHomePos() const {assert(this==me);return home;}
CCharString::CCharString(const char* name,long length):PStringData(0){
    assert(length==-1); ++strings;
    StringData* data = new StringData;
    data->value=name; data->length=strlen(name); data->capacity=data->length+1;
    data->flags=0; data->refs=1;
    PStringData=reinterpret_cast<CCharStringData*>(data);
}
CCharString::~CCharString(){assert(--strings>=0);delete reinterpret_cast<StringData*>(PStringData);}
bool CScriptThing::MsgIsHitBy(const CCharString& s) const {if(inArena)return !strcmp(text(s),"WhisperAlly")?hit==5:hit==2;message(this,s);return !visits && kind==1;}
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& s) const {
    if(inArena)return !strcmp(text(s),"WhisperAlly")?hit==6:hit==3 || hit==4;
    message(this,s);assert(visits || kind!=1);return !visits && kind>=2;
}
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a,const CCharString& s) const {
    if(inArena){assert(a==HERO_ABILITY_HEAL_LIFE_SPELL);return hit==4;}
    message(this,s);assert(!visits && kind>=2 && a==HERO_ABILITY_HEAL_LIFE_SPELL);return kind==3;
}
bool CScriptThing::MsgIsTalkedToBy(const CCharString& s) const {message(this,s);return !visits && (mode&1);}
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& p){assert((this==woman || this==enemy) && !predicates++ && p());CheckPredicate(p);}
#ifndef FABLE_TEST_WITH_GHOST_THREAD
bool CEntityScriptBase::IsActiveThreadTerminating() const {assert((this==woman || this==enemy) && ++ticks<128);return ticks==stopAt || (inArena && frames==2);}
#else
namespace {
unsigned char process[64];
void* methods[7];
CScriptBase* FABLE_FASTCALL getParent(Woman* e,void*) {
    assert(e==woman && ++ticks<128);process[5]=ticks==stopAt;return parent;
}
}
#endif
void Quest::AddBadDeed(EBadDeeds which) {
    assert(this==parent && which==BD_VIOLENCE && !deeds++ && paused && AffairProbe::talking());
}
bool Handle::IsValid() const {return valid;}
void Handle::Release(){assert(valid && this==actor);valid=false;}
void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
CScriptThing Handle::GetScriptThing() const {assert(this==actor && valid);return CScriptThing();}
void Handle::Speak(const CScriptThing& who,const char* line,ETextGroupSelectionMethod group,bool a,bool b,bool c){
    assert(&who==hero && this==actor && valid && !group && !a && b && !c && paused && (mode&8));
    assert(!strcmp(line,commands?"TEXT_QST_048_AFFAIRWOMAN_BUSY":"TEXT_QST_048_AFFAIRWOMAN_ON_HIT"));
    ++spoke;waits=delay;
}
void Handle::ClearAllActions(){assert(this==actor && valid && !actions++);}
void Handle::ClearCommands(){assert(this==actor && actions && !commands++);}
bool Handle::IsPerformingScriptTask() const {assert(this==actor && valid);if(!waits)return false;--waits;return true;}
void Handle::PlayAnimation(const CCharString& key,bool a,bool b,bool c,bool d,bool e,bool f,bool g) {
    assert(this==actor && valid && !a && b && !c && d && e==NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations && !f && !g);
    int bit=!strcmp(text(key),"RECEIVE_KISS")?2:4;
    assert(bit==2 || !strcmp(text(key),"RECEIVE_HUG"));assert((mode&bit) && !(anim&bit));anim|=bit;
}
void Handle::MoveToPosition(const C3DVector&,float f,EScriptEntityMoveType m,bool a,bool b){
    assert(this==actor && valid && !f && !a && b && !waits);
    if(controls){assert(m==ENTITY_MOVE_RUN);++running;}else{assert(m==ENTITY_MOVE_WALK);++walking;}
    waits=delay;
}
bool FABLE_FASTCALL IsDistanceFromThingToPositionOver(const CScriptThing& t,const C3DVector&,float d){
    if(d==0.1f){assert(&t==me);return !visits && motions>0;}
    assert(d==2 && &t!=me);return (controls?running:walking)<motions;
}
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& t,const CScriptThing& w,float f) {
    assert(&t==me && &w==wife && f==5);return ++visits>delay;
}
namespace {
void FABLE_FASTCALL step(Game* g,void*) {assert(g==&game && ++frames<80);}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*) {assert(g==&game);return hero;}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing& t,Handle& h,EScriptAIPriority p){
    assert(g==&game && &t==me && !valid && p==SCRIPT_AI_PRIORITY_HIGHEST);
    if(++attempts<=retries)return false;
    attempts=0;++started;actor=&h;return valid=true;
}
CScriptThing* FABLE_FASTCALL lookup(Game* g,void*,CScriptThing* out,const CCharString& name){
    static const char* names[]={"NOVI_AffairWife","NOVI_AffairMan","AffairWomanRunOffPoint"};
    assert(g==&game && lookups<3 && !strcmp(text(name),names[lookups]));
    (lookups==0?wife:lookups==1?man:point)=out;++lookups;return new(out) CScriptThing;
}
void FABLE_FASTCALL movie(Game* g,void*,const CCharString& key,Movie& handle){
    assert(g==&game && !movies && !paused && !*text(key));
    assert(AffairProbe::talking() && !handle.PImp.Data && !handle.PImp.Info);
    activeMovie = &handle;
    ++movies;
    ++movieCount;
}
void FABLE_FASTCALL pauseAll(Game* g,void*,bool on){assert(g==&game && movies && on!=(paused!=0));paused=on;}
float FABLE_FASTCALL health(Game* g,void*,const CScriptThing&){assert(g==&game && paused);return mode&8?1.f:0.f;}
void FABLE_FASTCALL face(Game* g,void*,const CScriptThing& t,const CScriptThing& target,bool f) {
    assert(g==&game && paused && &t==man && !f && &target==(turns?me:hero));++turns;
}
void FABLE_FASTCALL control(Game* g,void*,const CScriptThing& t,bool b){
    assert(g==&game && &t==me && b && !controls++);
}
void FABLE_FASTCALL pushable(Game* g,void*,CScriptThing t,bool b){assert(g==&game && b && controls++==1);}
bool FABLE_FASTCALL visible(Game* g,void*,const C3DVector&){assert(g==&game && !valid);return screen++<delay;}
void FABLE_FASTCALL dismiss(Game* g,void*,const CScriptThing& t,bool a,bool b) {
    assert(g==&game && &t==me && !a && b && !removed++ && !valid && screen==delay+1);
}

void FABLE_FASTCALL setFaction(Game* g,void*,const CScriptThing& t,const CCharString& name) {
    assert(g==&game && &t==me && !strcmp(text(name),"FACTION_MONSTERS") && !factions++);
}
long FABLE_FASTCALL healthBar(Game* g,void*,const CScriptThing& t,const CRGBColour& c,const CCharString& name,float scale) {
    assert(g==&game && &t==me && species<3 && !icons++ && !strcmp(text(name),expectedIcons[species]));
    assert(c.R==255 && c.G==255 && !c.B && c.A==255 && scale==1.0f);
    return 37;
}
long FABLE_FASTCALL readClock(Game* g,void*,long id) {
    assert(g==&game && id==77);
    return clockValue;
}
void FABLE_FASTCALL writeClock(Game* g,void*,long id,long value) {
    assert(g==&game && id==77 && value==10 && sounds==1 && !timerSets++);
}
CScriptThing* FABLE_FASTCALL nearest(Game* g,void*,CScriptThing* p,const CScriptThing& t,const CCharString& key) {
    assert(g==&game && &t==hero && !strcmp(text(key),"ArenaSpawn"));
    point=p;
    return new(p) CScriptThing;
}
CScriptThing* FABLE_FASTCALL whistle(Game* g,void*,CScriptThing* p,const CCharString& key) {
    assert(g==&game && !strcmp(text(key),"WhisperAlly"));
    point=p;
    return new(p) CScriptThing;
}
void FABLE_FASTCALL targetEnemy(Game* g,void*,const CScriptThing& t,const CScriptThing& target) {
    assert(g==&game && &t==me && &target==(hit==5 || hit==6 ? point : hero) && !targets++);
}
unsigned long FABLE_FASTCALL play(Game* g,void*,const CScriptThing& t,const CCharString& key) {
    assert(g==&game && &t==point && !strcmp(text(key),"crowd") && !sounds++);
    return 1;
}
int one(int stop){
    stopAt=stop;ticks=frames=visits=attempts=started=predicates=lookups=deeds=spoke=anim=0;
    turns=commands=actions=controls=walking=running=screen=removed=waits=movieCount=0;
    valid=false;actor=0;AffairProbe::init();AffairProbe::run();
    assert(!objects && !strings && !movies && !paused && predicates==1);
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
    assert(things==2);
#endif
    if(stop)assert(stop==ticks && !removed);
    else {
        AffairProbe::finished();
        assert(lookups==3 && removed && controls==2 && deeds==(kind==1 || kind==2));
        assert(walking==motions && running==motions && visits==delay+1 && anim==(mode&6));
        assert(movieCount==deeds+(mode&1) && started==movieCount+1 && turns==2*(mode&1));
        assert(commands==(mode&1) && spoke==(mode&8?movieCount:0));
        assert(frames==1+retries*started+2*motions*(1+delay)+spoke*delay+2*delay);
    }
    ++checks;return ticks;
}
}
void CEntityScriptBase::Init(){abort();}
void CEntityScriptBase::OnInterrupted(){abort();}
void CEntityScriptBase::OnPredicateFail(){abort();}
void CEntityScriptBase::OnPersist(CPersistContext&){abort();}
void Woman::Init(){abort();}
CScriptBase* Woman::GetParentScript() const {return &ParentClass;}
template<class T> static void require(T ptr){assert(ptr!=0);}

// Standalone service boundary. The owner links supply these implementations.
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CScriptThing::CScriptThing() {}
CScriptThing::CScriptThing(const CScriptThing& other) : PImp(other.PImp) {}
CEntityScriptBase::~CEntityScriptBase() {}
Movie::CScriptGameResourceObjectMovieBase() {}
Movie::~CScriptGameResourceObjectMovieBase() {}
int main(){
    require(&CEntityScriptBase::SetPredicate);require(&CEntityScriptBase::IsActiveThreadTerminating);
    require(&Quest::AddBadDeed);require(&IsDistanceFromThingToPositionOver);require(&IsDistanceBetweenThingsUnder);
    require(&Handle::IsValid);require(&Handle::Release);
    AffairProbe::prime();{Movie sample;}
    {CCharString test("");}
    slots[7]=(void*)step;slots[8]=(void*)start;slots[70]=(void*)getHero;slots[72]=(void*)lookup;slots[108]=(void*)dismiss;
    slots[264]=(void*)health;slots[370]=(void*)movie;slots[379]=(void*)pauseAll;slots[421]=(void*)visible;
    slots[475]=(void*)face;slots[529]=(void*)control;slots[844]=(void*)pushable;
    *reinterpret_cast<Game**>(entity.data+4)=&game;
    *reinterpret_cast<Quest**>(entity.data+20)=parent;
#ifdef FABLE_TEST_WITH_GHOST_THREAD
    *reinterpret_cast<void***>(entity.data)=methods;methods[3]=(void*)getParent;
    *reinterpret_cast<void**>(base.data+0x2c)=process;
#endif
    me=new(entity.data+8) CScriptThing;
    CScriptThing target;hero=&target;AffairProbe::factory(target);
    {CScriptThing copy(target);}
    for(kind=0;kind<4;++kind)for(mode=0;mode<16;++mode)for(motions=0;motions<3;++motions)
    for(retries=0;retries<2;++retries)for(delay=0;delay<3;++delay){
        NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations=delay==1;
        int n=one(0);for(int i=1;i<=n;++i)one(i);
    }
    me->~CScriptThing();
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    slots[72]=(void*)whistle; slots[77]=(void*)nearest;
    slots[89]=(void*)writeClock; slots[90]=(void*)readClock;
    slots[325]=(void*)healthBar; slots[451]=(void*)targetEnemy;
    slots[601]=(void*)setFaction; slots[689]=(void*)play;
    AffairProbe::arena(target);
    printf("00f1a990_TEST PASS %d arena cases\n",arenaChecks);
    printf("00db1f00_TEST PASS %d conversation, movement and cancellation cases\n",checks);
    assert(cloneTests);
    printf("predicate clone contexts %u\n",cloneTests);
    printf("00ef7ab0_TEST PASS joint script and predicate exercise\n");
    return 0;
}
