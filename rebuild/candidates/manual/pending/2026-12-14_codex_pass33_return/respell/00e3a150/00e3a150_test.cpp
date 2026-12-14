#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_BordelloScript.h"


typedef NScript::CV_BordelloScript Quest;
namespace {
union Image { double align; unsigned char bytes[sizeof(Quest)]; } image;
Quest* owner=reinterpret_cast<Quest*>(image.bytes);
void* slots[656];
struct Game { void** table; } game={slots};
unsigned char state[64];
int polls,cancel,frames;
void init(int at) {
    memset(image.bytes,0,sizeof(image.bytes));
    owner->Game=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<void**>(image.bytes+0x2c)=state;
    polls=frames=0; cancel=at; state[5]=(at==1);
}
}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating() {
    assert((void*)this==owner && ++polls<100);
    return polls==cancel;
}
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

inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
static int strings;
static const char* text(const CCharString& s) { return *reinterpret_cast<const char* const*>(&s); }
inline CCharString::CCharString(const char* value,long length):PStringData(0) {
    assert(length==-1); ++strings;
    *reinterpret_cast<const char**>(this)=value;
}
inline CCharString::~CCharString() { assert(strings>0); --strings; }
namespace {
int arrival,delay,held,opened,disabled,lookups,readCount;
CScriptThing hero;
CScriptThing* target;
static void FABLE_FASTCALL advance(Game* g,void*) {
    assert(g==&game && ++frames<90);
    state[5]=frames==cancel;
    if(frames>=arrival+delay) owner->HeroFoundDeedsLocation=true;
}
static bool FABLE_FASTCALL loaded(Game* g,void*,const CCharString& region) {
    assert(g==&game && !strcmp(text(region),"Bordello"));
    return frames>=arrival;
}
static CScriptThing* FABLE_FASTCALL findTarget(Game* g,void*,CScriptThing* out,const CCharString& name) {
    assert(g==&game && !strcmp(text(name),"M_HiddenDeeds") && !lookups++);
    target=new(out) CScriptThing;
    return target;
}
static CScriptThing* FABLE_FASTCALL getHero(Game* g,void*) { assert(g==&game); return &hero; }
static bool FABLE_FASTCALL has(Game* g,void*,const CCharString& item,const CScriptThing& actor) {
    assert(g==&game && !strcmp(text(item),"OBJECT_DEEDS_BORDELLO") && &actor==&hero);
    ++readCount;
    return frames>=arrival+delay+held;
}
}
static void setup() {
    slots[7]=(void*)advance; slots[12]=(void*)loaded; slots[70]=(void*)getHero;
    slots[72]=(void*)findTarget; slots[184]=(void*)has;
    init(0);
    assert(!owner->IsActiveThreadTerminating());
    { CCharString sample("test"); }
}
static void FABLE_FASTCALL limbo(Game* g,void*,const CScriptThing& value,bool hide,bool flag) {
    assert(g==&game && &value==target && flag && lookups==1);
    if(hide) { assert(!disabled++ && frames==arrival); }
    else { assert(!opened++ && frames==arrival+delay && disabled==1); }
}
int main() {
    setup(); slots[453]=(void*)limbo;
    int runs=0;
    for(arrival=0;arrival<5;++arrival)
    for(delay=0;delay<5;++delay)
    for(held=0;held<5;++held)
    for(int found=0;found<2;++found) {
        const int total=arrival+(found ? 0 : delay+held);
#ifdef FABLE_TEST_WITH_THREAD_OWNER
        int limit=total;
#else
        int limit=total+(found ? 2 : 3);
#endif
        for(int stop=0;stop<=limit;++stop) {
            init(stop);
            state[5]=0;
            owner->HeroFoundDeeds=found!=0;
            owner->HeroFoundDeedsLocation=delay==0;
            lookups=readCount=disabled=opened=0;
            owner->WatchForDeedStatus();
            assert(!strings && owner->HeroFoundDeeds==(found || !stop));
            assert(lookups==disabled && opened<=disabled);
            if(!stop) assert(frames==total && opened==!found && readCount==(found?0:held+1));
#ifdef FABLE_TEST_WITH_THREAD_OWNER
            else assert(frames==stop);
#else
            else assert(polls==stop);
#endif
            ++runs;
        }
    }
    printf("00e3a150_TEST PASS %d deed and interruption cases\n",runs);
    return 0;
}
