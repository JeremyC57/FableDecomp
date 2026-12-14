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
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/NScript_CQR_EscortTraderScript.h"

typedef NScript::CQR_EscortTraderScript Quest;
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
inline CCharString::CCharString():PStringData(0) { ++strings; }
namespace {
int resultDelay,exitDelay,mode,startFailure,endCount,displayed,loadedChecks,deactivated,lookups;
struct Actor { void** table; } trader;
void* methods[76];
static void FABLE_FASTCALL nextFrame(Game* g,void*) {
    assert(g==&game && ++frames<40);
    if(frames==resultDelay) {
        owner->MissionFailed=startFailure!=0;
        owner->MissionSucceeded=!startFailure;
    }
    if(mode==0 && frames==resultDelay+exitDelay) owner->TraderAtDestination=true;
    state[5]=frames==cancel;
}
static void FABLE_FASTCALL show(Game* g,void*,bool visible) {
    assert(g==&game && !visible && endCount==1 && !displayed++);
}
static bool FABLE_FASTCALL alive(Actor* self,void*) {
    assert(self==&trader && displayed==1);
    return mode!=1 || frames<resultDelay+exitDelay;
}
static CScriptThing* FABLE_FASTCALL getTrader(Game* g,void*,CScriptThing* out,const CCharString& name) {
    assert(g==&game && !strcmp(text(name),"TraderToEscort") && displayed && !lookups++);
    new(out) CScriptThing;
    if(mode!=3) out->PImp.Data=reinterpret_cast<CScriptThing*>(&trader);
    return out;
}
static bool FABLE_FASTCALL region(Game* g,void*,CCharString& value) {
    assert(g==&game && text(value)==0 && lookups==1);
    ++loadedChecks;
    return mode==2 && frames>=resultDelay+exitDelay;
}
#ifdef FABLE_TEST_WITH_MISSION_OWNER
}
static CCharString* FABLE_FASTCALL missionName(Game*,void*,CCharString*);
namespace {
#endif
static CCharString* FABLE_FASTCALL active(Game* g,void*,CCharString* out) {
#ifdef FABLE_TEST_WITH_MISSION_OWNER
    if(!displayed) return missionName(g,0,out);
#endif
    assert(g==&game && displayed);
    return new(out) CCharString("escort");
}
static void FABLE_FASTCALL deactivate(Game* g,void*,const CCharString& name,unsigned long delay) {
    assert(g==&game && !strcmp(text(name),"escort") && !delay && !deactivated++);
}
}
#ifdef FABLE_TEST_WITH_MISSION_OWNER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"
CDefPointer<const CScriptDef> pGlobalScriptDef;
namespace {
union Store { double align; unsigned char bytes[sizeof(CScriptDef)]; } store;
CScriptDef* rules=reinterpret_cast<CScriptDef*>(store.bytes);
int wide,route,removed,awards,failed,completed,requests;

void FABLE_FASTCALL allow(Game* g,void*,const CCharString& from,const CCharString& to,bool value) {
    assert(g==&game && !endCount++ && !route++ && value && !strcmp(text(from),"GreatwoodEntrance") && !strcmp(text(to),"OrchardFarm"));
}
CCharString* FABLE_FASTCALL name(Game* g,void*,CCharString* out) {
    assert(g==&game && route==1 && requests++<2);
    return new(out) CCharString("escort");
}
void FABLE_FASTCALL removeCard(Game* g,void*,const CCharString& quest) {
    assert(g==&game && !removed++ && requests==1 && !strcmp(text(quest),"escort"));
}
void FABLE_FASTCALL renown(Game* g,void*,long value) {
    assert(g==&game && removed==1 && !owner->MissionFailed && !awards++ && value==rules->EscortTraderRenown);
}
void FABLE_FASTCALL complete(Game* g,void*,const CCharString& quest,bool a,bool b,bool c) {
    assert(g==&game && !completed++ && !a && !b && !c && awards==1 && owner->MissionSucceeded);
    assert(!strcmp(text(quest),"escort") && requests==2);
}
void FABLE_FASTCALL fail(Game* g,void*,const CCharString& quest,bool a,const CWideString&,bool b) {
    assert(g==&game && !failed++ && !a && !b && removed==1 && wide==1 && owner->MissionFailed);
    assert(!strcmp(text(quest),"escort") && requests==2);
}
}
static CCharString* FABLE_FASTCALL missionName(Game* g,void*,CCharString* out) { return name(g,0,out); }
inline CWideString::CWideString(const wchar_t* value) { assert(value && !*value); ++wide; }
inline CWideString::~CWideString() { assert(wide==1); --wide; }
#else
inline void NScript::CQR_EscortTraderScript::EndMission() {
    assert(this==owner && (MissionSucceeded!=MissionFailed) && !endCount++);
}
#endif
int main() {
    slots[7]=(void*)nextFrame; slots[321]=(void*)show;
    slots[72]=(void*)getTrader; slots[22]=(void*)region;
    slots[655]=(void*)active; slots[281]=(void*)deactivate;
    trader.table=methods; methods[75]=(void*)alive;
    init(0);
    owner->MissionSucceeded=true;
#ifdef FABLE_TEST_WITH_MISSION_OWNER
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=rules;
    rules->EscortTraderRenown=207;
    slots[354]=(void*)allow; slots[294]=(void*)removeCard;
    slots[161]=(void*)renown; slots[288]=(void*)complete; slots[289]=(void*)fail;
    { CWideString empty(L""); }
#else
    owner->EndMission();
#endif
    assert(!owner->IsActiveThreadTerminating());
    { CCharString regionName; CCharString textName("sample"); CScriptThing handle; }
    int cases=0;
    for(startFailure=0;startFailure<=1;++startFailure)
    for(mode=0;mode<4;++mode)
    for(resultDelay=0;resultDelay<=5;++resultDelay)
    for(exitDelay=0;exitDelay<=5;++exitDelay) {
        const int total=resultDelay+(mode==3 ? 0 : exitDelay);
#ifdef FABLE_TEST_WITH_THREAD_OWNER
        const int finalPoll=total;
#else
        const int finalPoll=total+2;
#endif
        for(int stop=0;stop<=finalPoll;++stop) {
            init(stop); state[5]=0;
            owner->MissionFailed=!resultDelay && startFailure;
            owner->MissionSucceeded=!resultDelay && !startFailure;
            owner->TraderAtDestination=mode==0 && exitDelay==0;
            endCount=displayed=loadedChecks=deactivated=lookups=0;
#ifdef FABLE_TEST_WITH_MISSION_OWNER
            route=removed=awards=failed=completed=requests=0;
#endif
            owner->WatchForTermination();
#ifdef FABLE_TEST_WITH_MISSION_OWNER
            assert(!wide && removed==endCount && completed+failed==endCount);
            assert(failed==startFailure*endCount && requests==endCount*2);
#endif
            assert(!strings && displayed==endCount && lookups==displayed && deactivated==!stop);
            if(!stop) {
                assert(frames==total && endCount==1);
                assert(loadedChecks==(mode==3 ? 0 : exitDelay+(mode==2)));
            }
#ifdef FABLE_TEST_WITH_THREAD_OWNER
            else assert(frames==stop && endCount==(stop>resultDelay));
#else
            else assert(polls==stop && endCount==(stop>resultDelay+1));
#endif
            ++cases;
        }
    }
    printf("00e1e530_TEST PASS %d termination paths\n",cases);
    return 0;
}
