#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_RESTART_MARKER_PASS33
#define FABLE_RETAIL_AMBUSH_POINT_VIRTUALS_PASS33
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NSCRIPT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_HANGING_TREE_EVIL_AMBUSH_POINT
#include "rebuild_abi.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CQ_HangingTreeEvilScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"


namespace {
typedef NScript::CQ_HangingTreeEvilScript Quest;
typedef Quest::CHTE_AmbushPoint Point;
template<class T> union Image { double align; unsigned char data[sizeof(T)]; };
Image<Quest> owner;
Image<C3DVector> position;
Image<CScriptThing> hero;
unsigned long thread[16];
void* slots[917];
void** game=slots;
const char* current;
int nearAt, cancel, frames, queries, checks, spawns, removed, positions, dataCalls;
const CScriptThing* ambush;
void check(bool ok) { if (!ok) abort(); }
void setStop(bool value) { reinterpret_cast<unsigned char*>(thread)[5]=value; }
CScriptThing& FABLE_FASTCALL Hero(void* receiver,void*)
{
    check(receiver==&game);
    return *reinterpret_cast<CScriptThing*>(hero.data);
}
void FABLE_FASTCALL Frame(void* receiver, void*)
{
    check(receiver==&game && ++frames==queries && frames<=nearAt);
    setStop(cancel==frames);
}
void FABLE_FASTCALL Remove(void* receiver,void*,const CScriptThing& point,bool first,bool second)
{
    check(receiver==&game && spawns==2 && &point==ambush && !first && second);
    ++removed;
}
}

inline bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& point,const CScriptThing& target,float limit)
{
    check(&point==ambush && static_cast<const void*>(&target)==hero.data && limit==35.0f);
    bool reached=queries++==nearAt;
    if (reached) setStop(cancel==queries);
    return reached;
}

inline CCharString::CCharString(const char* text, long len) : PStringData(0)
{
    check(len==-1 && !current);
    current=text;
}
inline CCharString::~CCharString() { current=0; }
inline CBaseClass::CBaseClass() {}
inline CScriptThing::CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) {}
inline CScriptThing::~CScriptThing() {}
inline CEntityScriptBase::~CEntityScriptBase() {}
inline void CEntityScriptBase::Init() { abort(); }
inline void CEntityScriptBase::OnPersist(CPersistContext&) { abort(); }
inline void CEntityScriptBase::OnPredicateFail() { abort(); }
inline void CEntityScriptBase::OnInterrupted() { abort(); }
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CEntityScriptBase::IsActiveThreadTerminating() const
{
    check(&Me==ambush);
    return ++checks==cancel;
}
#endif

// Unused script slots are supplied only in the isolated test.
#ifndef FABLE_TEST_WITH_SCRIPT_SLOTS
inline void CScriptThing::DecrementScriptCounter() { abort(); }
inline bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
inline float CScriptThing::GetAngleXY() const { abort(); }
inline CCharString CScriptThing::GetCurrentMapName() const { abort(); }
inline EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
inline CCharString CScriptThing::GetDefName() const { abort(); }
inline C3DVector CScriptThing::GetFocalPos() const { abort(); }
inline CCharString CScriptThing::GetHomeMapName() const { abort(); }
inline C3DVector CScriptThing::GetHomePos() const { abort(); }
inline const CCharString& CScriptThing::GetName() const { abort(); }
inline CThing* CScriptThing::GetPThing() const { abort(); }
inline FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
inline long CScriptThing::GetScriptCounter() { abort(); }
inline void CScriptThing::IncrementScriptCounter() { abort(); }
inline bool CScriptThing::IsAwareOfHero() const { abort(); }
inline bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
inline bool CScriptThing::IsDead() const { abort(); }
inline bool CScriptThing::IsNull() const { abort(); }
inline bool CScriptThing::IsOpenDoor() const { abort(); }
inline bool CScriptThing::IsSneaking() const { abort(); }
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
inline long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
inline bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsKicked() const { abort(); }
inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
inline bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
inline bool CScriptThing::MsgOpenedChest() const { abort(); }
inline bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
inline bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
inline bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
inline bool CScriptThing::MsgPerformedFlourish() const { abort(); }
inline bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
inline bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
inline bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
inline bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
inline bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
inline void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
inline void CScriptThing::SetAsUsable(bool) { abort(); }
inline void CScriptThing::SetDataString(const CCharString&) { abort(); }
inline void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
inline void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
inline void CScriptThing::UpdateThingAttachment() { abort(); }
inline bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }
inline bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
inline bool CScriptThing::IsAlive() const { abort(); }
#endif

inline CCharString CScriptThing::GetDataString() const
{
    check(this==ambush && !spawns);
    ++dataCalls;
    return CCharString("AMBUSH_DATA");
}
inline const C3DVector& CScriptThing::GetPos() const
{
    check(this==ambush && positions++==spawns);
    return *reinterpret_cast<const C3DVector*>(position.data);
}
inline void NScript::CQ_HangingTreeEvilScript::SpawnEnemies(const C3DVector& pos,CCharString type,long count)
{
    check(static_cast<void*>(this)==owner.data && static_cast<const void*>(&pos)==position.data);
    check(current && !strcmp(current,spawns ? "CREATURE_BS_GUARD_CROSSBOW" : "AMBUSH_DATA"));
    check(count==(spawns ? 1 : 2));
    ++spawns;
}

// The production factory owns both the entity vtable and counted cleanup.
template<> CCountedPointer<CEntityScriptBase>::~CCountedPointer();
template<class T> struct FixtureService : T { virtual ~FixtureService() {} };
template struct FixtureService<CEntityScriptBase>;
int main()
{
    slots[7]=reinterpret_cast<void*>(&Frame);
    slots[70]=reinterpret_cast<void*>(&Hero);
    slots[108]=reinterpret_cast<void*>(&Remove);
    void* interfacePtr=&game;
    memcpy(owner.data+64,&interfacePtr,4);
    Quest& quest=*reinterpret_cast<Quest*>(owner.data);
    CScriptThing me;
    CScriptThing copy(me);
    // Check the standalone fixture interfaces before dispatching Main.
    {
        CCountedPointer<CEntityScriptBase> entry=Point::Alloc(quest,0,me);
        CEntityScriptBase& point=*entry.Get();
        check(entry.GetReferenceCount()==1 && point.GetParentScript()==&quest);
        point.Init();
        ambush=reinterpret_cast<CScriptThing*>(reinterpret_cast<char*>(&point)+8);
        nearAt=0;
        check(IsDistanceBetweenThingsUnder(*ambush,*reinterpret_cast<CScriptThing*>(hero.data),35.0f));
#ifndef FABLE_TEST_WITH_THREAD_OWNER
        cancel=1;
        check(point.IsActiveThreadTerminating());
#endif
        quest.SpawnEnemies(*reinterpret_cast<C3DVector*>(position.data),CCharString("AMBUSH_DATA"),2);
        check(spawns==1 && !current);
    }
    int runs=0;
    for (nearAt=0;nearAt<96;++nearAt) {
        for (cancel=0;cancel<=nearAt+1;++cancel) {
            frames=queries=checks=spawns=removed=positions=dataCalls=0;
            setStop(false);
            quest.PActiveThread=cancel?reinterpret_cast<CSpawnedFuncBase*>(thread):0;
            CCountedPointer<CEntityScriptBase> entry=Point::Alloc(quest,0,me);
            CEntityScriptBase& point=*entry.Get();
            check(entry.GetReferenceCount()==1 && point.GetParentScript()==&quest);
            point.Init();
            ambush=reinterpret_cast<CScriptThing*>(reinterpret_cast<char*>(&point)+8);
            point.Main();
            check(queries==(cancel ? cancel : nearAt+1));
            check(frames==(cancel && cancel<=nearAt ? cancel : nearAt));
#ifndef FABLE_TEST_WITH_THREAD_OWNER
            check(checks==queries);
#endif
            check(spawns==(cancel?0:2) && positions==spawns && !current);
            check(dataCalls==(cancel?0:1) && removed==dataCalls);
            ++runs;
        }
    }
    printf("00d6bac0_TEST PASS (%d cases)\n",runs);
    return 0;
}
