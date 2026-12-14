#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_MAIN_PASS32
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/CV_MurderTwistFinalScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"

static void check(bool ok) { if (!ok) std::exit(1); }

#include <cassert>
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_text.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
typedef NScript::CV_MurderTwistFinalScript Quest;
typedef Quest::CMurderTwistAssassinGuard Guard;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
namespace {
union GuardImage { double align; unsigned char bytes[sizeof(Guard)]; } object;
union ParentImage { double align; unsigned char bytes[sizeof(Quest)]; } owner;
void* slots[896];
struct Interface { void** methods; } game = { slots };
CScriptThing* actor;
Handle* handle;
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CScriptThing::CScriptThing() {}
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
inline const C3DVector& CScriptThing::GetPos() const { abort(); }
#endif
typedef CScriptGameResourceObjectMovieBase Movie;
static struct Events {
    unsigned cases, checks, stop, frames, left, wait, line, movies, spoken;
    int kind, objects, strings;
    bool talk, enflamed, healthy, paused;
} ev;
static char pool[32][128];
static unsigned used;
static const char* text(const CCharString& s) {
    return *reinterpret_cast<const char* const*>(&s);
}
inline CBaseObject::CBaseObject() : IntelligentPointer(0) { ++ev.objects; }
inline CBaseObject::~CBaseObject() { assert(--ev.objects>=0); }
inline void CBaseObject::Validate() const { abort(); }
template<> inline CCountedPointer<Movie>::~CCountedPointer() { assert(!Data && !Info); }
inline CCharString::CCharString(const char* p,long n) : PStringData(0) {
    assert(n==-1); *reinterpret_cast<const char**>(this)=p; ++ev.strings;
}
inline CCharString::CCharString(const CCharString& s) : PStringData(0) {
    *reinterpret_cast<const char**>(this)=text(s); ++ev.strings;
}
inline CCharString::~CCharString() { assert(--ev.strings>=0); }
inline CCharString::operator const char*() const { return text(*this); }
inline CCharString FABLE_FASTCALL operator+(const char* first,const CCharString& second) {
    assert(used<32 && strlen(first)+strlen(text(second))<128);
    sprintf(pool[used],"%s%s",first,text(second));
    return CCharString(pool[used++]);
}
inline CCharString FABLE_FASTCALL operator+(const CCharString& a,const CCharString& b) {
    return text(a)+b;
}
inline CCharString FABLE_FASTCALL GFIntToCharString(long n) {
    assert(used<32 && n>=0 && n<3);
    sprintf(pool[used],"%ld",n);return CCharString(pool[used++]);
}
inline CCharString CScriptThing::GetDataString() const { assert(this==actor);return CCharString("_GUARD_"); }
static void source(const CScriptThing* who,const CCharString& key) {
    assert(who==actor && !strcmp(text(key),"SCRIPT_NAME_HERO"));
}
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString& key) const {
    source(this,key);return ev.talk;
}
inline bool CScriptThing::MsgIsHitBy(const CCharString& key) const {
    source(this,key);return ev.kind==1;
}
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& key) const {
    source(this,key);assert(ev.kind!=1);return ev.kind>=2;
}
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a,const CCharString& key) const {
    source(this,key);assert(ev.kind>=2 && a==HERO_ABILITY_HEAL_LIFE_SPELL);return ev.kind==3;
}
inline CScriptBase* Guard::GetParentScript() const {
    const_cast<Guard*>(this)->DoSayingThankYouToHero();
    return &ParentClass;
}
inline bool Quest::HasHeroEnflamedEntity(const CScriptThing& who) {
    assert((void*)this==owner.bytes && &who==actor); return ev.enflamed;
}
inline bool CEntityScriptBase::IsActiveThreadTerminating() const {
    assert((const void*)this==object.bytes && ev.checks<32); return ++ev.checks==ev.stop;
}
namespace {
void* handleMethods[27];
CScriptThing* FABLE_FASTCALL thing(Handle* self,void*,CScriptThing* out) {
    assert(self==handle && ev.paused); return new (out) CScriptThing;
}
void FABLE_FASTCALL speak(Handle* self,void*,const CScriptThing& whom,const char* key,
                          ETextGroupSelectionMethod method,bool a,bool b,bool c) {
    assert(self==handle && ev.paused && &whom==actor && ev.healthy);
    assert(method==GROUP_SELECT_NONE && !a && b && !c);
    char expected[128];
    if(!ev.spoken && ev.talk)
        sprintf(expected,"TEXT_QST_B07_HENCHMAN_THANKS_GUARD_%u",ev.line>2 ? 1 : ev.line);
    else strcpy(expected,"TEXT_QST_B07_HENCHMAN_DOUBLE_CROSSED_GUARD_");
    assert(!strcmp(expected,key)); ++ev.spoken;ev.left=ev.wait;
}
bool FABLE_FASTCALL busy(Handle* self,void*) {
    assert(self==handle && ev.paused);
    if(!ev.left) return false;
    --ev.left;return true;
}
void FABLE_FASTCALL frame(Interface* self,void*) {
    assert(self==&game && ev.paused && ++ev.frames<=8);
}
CScriptThing& FABLE_FASTCALL hero(Interface* self,void*) { assert(self==&game);return *actor; }
float FABLE_FASTCALL health(Interface* self,void*,const CScriptThing& who) {
    assert(self==&game && ev.paused && &who!=actor);return ev.healthy ? 1.0f : 0.0f;
}
void FABLE_FASTCALL begin(Interface* self,void*,const CCharString& key,Movie&) {
    assert(self==&game && !ev.paused && !*text(key));++ev.movies;
}
void FABLE_FASTCALL pause(Interface* self,void*,bool paused) {
    assert(self==&game && ev.paused!=paused);ev.paused=paused;
}
}
int main() {
    assert(&CEntityScriptBase::IsActiveThreadTerminating && &Quest::HasHeroEnflamedEntity);
    { Movie probe; CCharString s("init"); CCharString t="start"+s+GFIntToCharString(1);
      assert(!strcmp((const char*)t,"startinit1")); }
    assert(!ev.strings && !ev.objects);
    slots[7]=(void*)frame;slots[70]=(void*)hero;slots[264]=(void*)health;
    slots[370]=(void*)begin;slots[379]=(void*)pause;
    handleMethods[12]=(void*)thing;handleMethods[13]=(void*)speak;handleMethods[26]=(void*)busy;
    Guard* subject=reinterpret_cast<Guard*>(object.bytes);
    Quest* parent=reinterpret_cast<Quest*>(owner.bytes);
    *reinterpret_cast<Interface**>(object.bytes+4)=&game;
    *reinterpret_cast<Quest**>(object.bytes+20)=parent;
    handle=reinterpret_cast<Handle*>(object.bytes+28);
    actor=new (object.bytes+8) CScriptThing;

    *reinterpret_cast<void***>(handle)=handleMethods;
    unsigned cases=0;
    for(unsigned flags=0;flags<32;++flags) for(unsigned n=0;n<5;++n)
    for(unsigned wait=0;wait<5;++wait) for(unsigned stop=1;stop<=14;++stop) {
        memset(&ev,0,sizeof ev);used=0;
        ev.kind=flags&3;ev.talk=!!(flags&4);ev.enflamed=!!(flags&8);ev.healthy=!!(flags&16);
        ev.line=n;ev.wait=wait;ev.stop=stop;
        unsigned& line=*reinterpret_cast<unsigned*>(object.bytes+44);
        line=n;
        parent->AssassinState=Quest::ASSASSIN_STATE_1;
        check(subject->Guard::GetParentScript()==parent);
        unsigned polls=1+(ev.healthy ? wait+1 : 0);
        bool hit=(ev.kind==1 || ev.kind==2) && !ev.enflamed;
        unsigned beforeHit=ev.talk ? polls : 0;
        unsigned movies=(ev.talk && stop>1)+(hit && stop>beforeHit+1);
        unsigned total=beforeHit+(hit ? polls : 0);
        assert(ev.checks==(stop<total ? stop : total));
        assert(!ev.objects && !ev.paused && !ev.strings);
        assert(ev.movies==movies && ev.spoken==(ev.healthy ? movies : 0));
        unsigned next=ev.talk && stop>1 && n>2 ? 1 : n;
        assert(line==next+unsigned(ev.talk && stop>polls));
        assert(parent->AssassinState==(hit && stop>total ? Quest::ASSASSIN_STATE_2 : Quest::ASSASSIN_STATE_1));
        unsigned expectedFrames=0;
        for(unsigned j=0;j<ev.spoken;++j) {
            unsigned framesBeforeStop=stop-1-j*polls;
            expectedFrames+=framesBeforeStop<wait ? framesBeforeStop : wait;
        }
        assert(ev.frames==expectedFrames);
        ++cases;
    }
    printf("%u cases\n",cases);puts("00eb5d50_TEST PASS");return 0;
}
