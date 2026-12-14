#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/NScript_CQR_EscortTraderScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/TRetVoid.h"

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

struct RefCount { long users; void* release; void* item; };
struct ScriptValue { void* vtable; void* implementation; RefCount* count; };
struct Dispatch { void** vtable; };
static Dispatch game, trader;
static void* gameTable[0x548/4+1];
static void* traderTable[0x12c/4+1];
static unsigned char script[0x80];
static unsigned int stopCheck, killFrame, deadFrame, frame;
static unsigned int checks, killedChecks, aliveChecks, strings, destroyedStrings, removed, released, baseDestroyed;
static int healthBar;
static bool wasKilled;

template<class T> static T& at(void* base,unsigned int offset) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(base)+offset);
}

inline CScriptThing::CScriptThing(const CScriptThing& other)
    : CBaseClass(other), PImp(other.PImp) {}
inline CBaseClass::~CBaseClass()
{
    ScriptValue* value=reinterpret_cast<ScriptValue*>(this);
    assert(!value->implementation && !value->count);
    ++baseDestroyed;
}
#ifdef FABLE_TEST_WITH_THREAD_OWNER
static unsigned char threadState[64];
static void setThread(unsigned query)
{
    threadState[5]=(stopCheck==query);
}
#else
inline bool CScriptBase::IsActiveThreadTerminating()
{
    assert(static_cast<void*>(this)==script);
    return ++checks==stopCheck;
}
#endif
inline CCharString::CCharString(const char* literal, long length) : PStringData(0)
{
    assert(literal && literal[0]==0 && length==-1);
    ++strings;
    at<const char*>(this,0)=literal;
}
inline CCharString::~CCharString()
{
    assert(at<const char*>(this,0)[0]==0);
    ++destroyedStrings;
}
typedef NScript::CQR_EscortTraderScript Escort;
extern "C" bool __fastcall Killed(Dispatch* self,void*,const char** attacker) {
    assert(self==&trader && attacker && **attacker==0); ++killedChecks;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    if (frame==killFrame) setThread(frame+2);
#endif
    return frame==killFrame;
}
extern "C" bool __fastcall Alive(Dispatch* self,void*) {
    assert(self==&trader); ++aliveChecks; return frame<deadFrame;
}
extern "C" void __fastcall Next(Dispatch* self,void*) { assert(self==&game); ++frame;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    setThread(frame+1);
#endif
}
extern "C" void __fastcall Remove(Dispatch* self,void*,int id) {
    assert(self==&game && id==healthBar); ++removed;
}
extern "C" void __fastcall Release(Dispatch* self,void*) { assert(self==&trader); ++released; }
static void exercise(bool hasImplementation, unsigned int references) {
    unsigned int f=0,t=0,kq=0,aq=0,attempts=0;
    wasKilled=false;
    for(;;) {
        if(++t==stopCheck) break;
        ++attempts;
        if(hasImplementation) ++kq;
        if(hasImplementation && f==killFrame) {
            if(++t==stopCheck) break;
            if(++t==stopCheck) break;
            wasKilled=true;
            break;
        }
        if(hasImplementation) ++aq;
        if(!hasImplementation || f>=deadFrame) { ++t; break; }
        ++f;
    }
    frame=checks=killedChecks=aliveChecks=strings=destroyedStrings=removed=released=baseDestroyed=0;
    std::memset(script,0,sizeof(script));
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    at<void*>(script,0x2c)=threadState;
    setThread(1);
#endif
    at<void*>(script,0x40)=&game;
    at<int>(script,0x68)=healthBar;
    ScriptValue value={0,hasImplementation?&trader:0,0};
    if(references) {
        value.count=new RefCount;
        // Passing the handle by value takes one reference before WatchForTraderDead runs.
        value.count->users=references-1;
        value.count->release=reinterpret_cast<void*>(&Release);
        value.count->item=&trader;
    }
    reinterpret_cast<Escort*>(script)->WatchForTraderDead(
        *reinterpret_cast<const CScriptThing*>(&value));
    assert(frame==f && killedChecks==kq && aliveChecks==aq);
#ifndef FABLE_TEST_WITH_THREAD_OWNER
    assert(checks==t);
#endif
    assert(strings==attempts && destroyedStrings==attempts && baseDestroyed==1);
    assert(removed==unsigned(wasKilled) && (at<unsigned char>(script,0x4e)!=0)==wasKilled);
    assert(released==unsigned(references==1));
    if(references>1) { assert(value.count->users==long(references-1)); delete value.count; }
}
int main() {
    game.vtable=gameTable; trader.vtable=traderTable;
    gameTable[0x1c/4]=reinterpret_cast<void*>(&Next);
    gameTable[0x548/4]=reinterpret_cast<void*>(&Remove);
    traderTable[0x48/4]=reinterpret_cast<void*>(&Killed);
    traderTable[0x12c/4]=reinterpret_cast<void*>(&Alive);
    { CCharString empty(""); }
    assert(strings==1 && destroyedStrings==1);
    assert(!reinterpret_cast<Escort*>(script)->IsActiveThreadTerminating());
    unsigned long cases=0;
    for(stopCheck=0;stopCheck<=7;++stopCheck)
    for(killFrame=0;killFrame<=4;++killFrame)
    for(deadFrame=0;deadFrame<=4;++deadFrame)
    for(unsigned int has=0;has<=1;++has)
    for(unsigned int refs=0;refs<=3;++refs) {
#ifdef FABLE_TEST_WITH_THREAD_OWNER
        // No game callback separates the two cancellation polls after a kill.
        // The isolated test also simulates a change between these two reads.
        if (has && killFrame<=deadFrame && stopCheck==killFrame+3) continue;
#endif
        healthBar=int(cases)*31-1744;
        exercise(has!=0,refs);
        ++cases;
    }
    std::printf("%lu optimized object cases\n00e200b0_TEST PASS\n",cases);
}

