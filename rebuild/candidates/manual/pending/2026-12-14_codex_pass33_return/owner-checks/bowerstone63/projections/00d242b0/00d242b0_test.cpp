#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/CCountedPointer.h"
#define FABLE_TEST_RESTART_MARKER_PASS33
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "fable_compiler.h"
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#ifdef FABLE_TEST_WITH_CAST
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#endif
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30

#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "engine/C3DVector.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#define FABLE_RETAIL_BOWERSTONE_GUARD_MAIN_PASS33
#include "engine/CQ_BowerstoneTownLifeIntroScript.h"
#include "engine/CPredicateBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/EScriptAIPriority.h"
extern CGameScriptInterfaceBase* pDSTGame;
extern CDefPointer<const CScriptDef> pGlobalScriptDef;
CCharString __fastcall operator+(const CCharString& left, const char* right);   // 0x0099F600
#include "engine/fable_script_distance.h"
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString& talker) const { if (PImp.IsNull()) return false; return PImp->MsgIsTalkedToBy(talker); }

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

#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CPersistContext.h"
typedef NScript::CQ_BowerstoneTownLifeIntroScript Quest;
typedef Quest::CBowerstoneIntroGuard Guard;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
typedef std::map<CCharString,Handle> Cast;

namespace {
union Image { double align; unsigned char bytes[sizeof(Quest)]; } image;
Quest* const owner=reinterpret_cast<Quest*>(image.bytes);
struct Game { void** slots; };
void* slots[656];
Game game={slots};
int guardWait,heroWait,stop,polls,frames,guardStarts,heroStarts;
int init,alive,strings,handles,casts,entries,scenes,books,release,movies,freed;
int heroQueries,checks,finish,predicates;
bool paused,camera;
CScriptThing* hero;
CScriptThing* guard;
Handle* scripted;
Handle* starring;
const char* text(const CCharString& v) {return *reinterpret_cast<const char* const*>(&v);}
void FABLE_FASTCALL info(Game* g,void*,const CScriptThing& me,bool a,bool b,bool c) {
    assert(g==&game && &me==guard && !a && b && !c && !init++);
}
void FABLE_FASTCALL protect(Game* g,void*,const CScriptThing& me,bool a,bool b) {
    assert(g==&game && &me==guard && !a && b && init++==1);
}
void FABLE_FASTCALL frame(Game* g,void*) {
    assert(g==&game && frames==polls-(heroStarts ? 2 : 0));
    ++frames;
}
CScriptThing& FABLE_FASTCALL getHero(Game* g,void*) {
    assert(g==&game && guardStarts>guardWait && !owner->DoneGuardSpeech && casts==1);
    ++heroQueries;
    return *hero;
}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing& who,Handle& h,EScriptAIPriority priority) {
    assert(g==&game && priority==SCRIPT_AI_PRIORITY_HIGHEST && init==2 && predicates==1);
    if (&who==hero) {
        assert(guardStarts>guardWait && scripted && &h!=scripted && heroQueries==heroStarts+1);
        starring=&h;
        return heroStarts++==heroWait;
    }
    assert(&who==guard && !heroStarts && checks==1);
    scripted=&h;
    return guardStarts++==guardWait;
}
void FABLE_FASTCALL deleteMovie(void* data) {
    assert(data && !paused && !camera && books==2 && owner->DoneGuardSpeech);
    assert(!freed++);
}
void FABLE_FASTCALL startMovie(Game* g,void*,const CCharString& name,Movie& m) {
    assert(g==&game && !*text(name) && !movies++ && entries==2 && !m.PImp.Data && !m.PImp.Info);
    m.PImp.Data=&m;
    m.PImp.Info=new CCPPointerInfo(1,deleteMovie,&m);
}
void FABLE_FASTCALL pause(Game* g,void*,bool b) {
    assert(g==&game && movies && !freed && paused!=b && !camera);
    paused=b;
}
void FABLE_FASTCALL lock(Game* g,void*,bool b) {
    assert(g==&game && paused && camera!=b && scenes==int(!b));
    camera=b;
}
}

inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseObject::CBaseObject():IntelligentPointer(0) {++handles;}
inline CBaseObject::~CBaseObject() {assert(--handles>=0);}
inline CBaseObject& CBaseObject::operator=(const CBaseObject& r) {
    if (this==&r && !entries) return *this;
    assert(entries && entries<=2 && &r==(entries==1?starring:scripted));
    return *this;
}
inline void CBaseObject::Validate() const {abort();}
inline CCharString::CCharString(const char* v,long n):PStringData(0) {
    assert(n==-1);
    *reinterpret_cast<const char**>(this)=v;
    ++strings;
}
inline CCharString::~CCharString() {assert(--strings>=0);}
inline CScriptThing::CScriptThing() {++alive;}
inline CScriptThing::CScriptThing(const CScriptThing& t):CBaseClass(t),PImp(t.PImp) {++alive;}
inline CScriptThing::~CScriptThing() {assert(--alive>=0);}
inline bool CScriptThing::IsAlive() const {return true;}
inline const C3DVector& CScriptThing::GetPos() const {abort();}
inline CEntityScriptBase::~CEntityScriptBase() {}
inline void CEntityScriptBase::Init() {abort();}
inline void CEntityScriptBase::OnInterrupted() {abort();}
inline void CEntityScriptBase::OnPersist(CPersistContext&) {abort();}
inline void CEntityScriptBase::OnPredicateFail() {abort();}
inline bool CEntityScriptBase::IsActiveThreadTerminating() const {
    assert(&Me==guard && polls<80);
    return ++polls==stop;
}
inline void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& predicate) {
    assert(&Me==guard && !predicates++ && init==2 && predicate());
    NScript::CPredicateBase* clone=predicate.Clone();
    assert((*clone)());
    delete clone;
}
inline bool Handle::IsValid() const {
    assert(checks<2 && (!checks || this==scripted));
    return ++checks==2;
}
inline void Handle::Release() {
    assert(this==scripted && !paused && !camera && !release++);
}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool) {abort();}
inline void Handle::Speak(const CScriptThing&,const char*,ETextGroupSelectionMethod,bool,bool,bool) {abort();}
inline void Handle::FollowThing(const CScriptThing&,float,bool) {abort();}
inline CScriptThing Handle::GetScriptThing() const {abort();}
inline bool Handle::IsPerformingScriptTask() const {abort();}
template<> inline Cast::map():_M_t(std::less<CCharString>(),std::allocator<Cast::value_type>()) {assert(!casts++);}
template<> inline Cast::~map() {assert(!finish++ && freed==movies);}
template<> inline Handle& Cast::operator[](const CCharString& key) {
    assert(!strcmp(text(key),entries ? "Guard":"HERO") && entries<2);
    ++entries;
    // Isolated test service for the two map entries. Both actors are alive until the movie finishes.
    return entries==1 ? *starring : *scripted;
}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString& name,Cast&,std::map<CCharString,bool>* b,std::map<CCharString,CCharString>* c,bool e,bool f) {
    assert(!strcmp(text(name),"CS_BOWERSTONE_INTRO_TOWN") && !b && !c && !e && f);
    assert(entries==2 && !scenes++ && paused && camera);
}
inline void FABLE_FASTCALL AddLogbookTutorialEntry(const CCharString& entry) {
    assert(scenes==1 && !camera && paused && !owner->DoneGuardSpeech);
    assert(!strcmp(text(entry),books ? "TEXT_QST_LOG_TOWNS_PUBS":"TEXT_QST_LOG_TOWNS_LAWANDORDER"));
    ++books;
}
template<class T> struct Service : T { virtual ~Service() {} };
template struct Service<CEntityScriptBase>;
template struct Service<Handle>;
struct Base : CBaseObject {using CBaseObject::operator=;};
template<class T> static void require(T p) {assert(p!=0);}
int main() {
    CScriptThing me,player;
    hero=&player;
    {
        Base base;
        base.operator=(static_cast<CBaseObject&>(base));
        CScriptThing copy(me);
        CCharString sample("setup");
        Cast cast;
        require(&CEntityScriptBase::SetPredicate);
        require(&CEntityScriptBase::IsActiveThreadTerminating);
        require(&Handle::IsValid);
        require(&Handle::Release);
        require(&RunCutsceneMacro);
        require(&AddLogbookTutorialEntry);
        require(&Cast::operator[]);
    }
    slots[7]=(void*)frame;
    slots[8]=(void*)start;
    slots[70]=(void*)getHero;
    slots[360]=(void*)info;
    slots[370]=(void*)startMovie;
    slots[371]=(void*)lock;
    slots[379]=(void*)pause;
    slots[517]=(void*)protect;
    void* interfacePtr=&game;
    memcpy(image.bytes+64,&interfacePtr,4);
    int cases=0,played=0;
    for (guardWait=0;guardWait<16;++guardWait)
    for (heroWait=0;heroWait<16;++heroWait)
    for (int done=0;done<2;++done)
    for (stop=0;stop<=guardWait+(done?1:heroWait+3);++stop) {
        owner->DoneGuardSpeech=done!=0;
        polls=frames=guardStarts=heroStarts=init=casts=entries=scenes=books=release=movies=freed=0;
        heroQueries=checks=finish=predicates=0;
        scripted=starring=0;
        {
            CCountedPointer<CEntityScriptBase> point=Guard::Alloc(*owner,0,me);
            assert(point.GetReferenceCount()==1 && point.Get()->GetParentScript()==owner);
            guard=reinterpret_cast<CScriptThing*>(reinterpret_cast<char*>(point.Get())+8);
            CPersistContext context;
            point.Get()->OnPersist(context);
            point.Get()->OnPredicateFail();
            assert(point.Get()->GetParentScript()==owner && point.GetReferenceCount()==1);
            point.Get()->Init();
            point.Get()->Main();
            assert(alive==3 && init==2 && predicates==1 && !strings && !handles && !camera && !paused);
            assert(polls==(stop ? stop:guardWait+(done?1:heroWait+3)));
            assert(guardStarts==((stop && stop<=guardWait)?stop:guardWait+1));
            bool second=!done && (!stop || stop>guardWait+2);
            assert(casts==int(second) && finish==casts);
            assert(heroStarts==(second ? (stop && stop<=guardWait+heroWait+2 ? stop-guardWait-2:heroWait+1):0));
            assert(heroQueries==heroStarts);
            assert(frames==guardStarts+heroStarts-int(guardStarts>guardWait)-int(heroStarts>heroWait));
            assert(release==int(!stop) && checks==1+release);
            assert(owner->DoneGuardSpeech==(done || !stop));
            assert(scenes==int(!done && !stop) && books==2*scenes && entries==books);
            assert(freed==scenes && movies==scenes);
            played+=scenes;
        }
        assert(alive==2);
        ++cases;
    }
    printf("00d242b0_TEST PASS %d cases and %d movie callbacks\n",cases,played);
    return 0;
}
