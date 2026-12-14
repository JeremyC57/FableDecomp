#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
struct ScriptProbe;
#define private private: friend struct ScriptProbe; private
#define protected protected: friend struct ScriptProbe; protected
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

#define FABLE_TEST_DRAGON_GATE_CTOR
#include "engine/CPersonalScript_GlobalThingsScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#include "engine/CIsThingAlive.h"
#undef private
#undef protected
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
inline CCharString CScriptThing::GetDataString() const { abort(); }
#endif

typedef NScript::CPersonalScript_GlobalThingsScript Quest;
typedef Quest::CDragonGate Entity;
using NScript::CQ_SunnyvaleMasterData;
static int released;
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CScriptThing::CScriptThing(){}
#ifndef FABLE_TEST_WITH_REAL_COPY
inline CScriptThing::CScriptThing(const CScriptThing& other):CBaseClass(other),PImp(other.PImp){}
#endif
inline CScriptThing::~CScriptThing(){}
inline bool CScriptThing::IsAlive() const {abort();}
inline const C3DVector& CScriptThing::GetPos() const {abort();}
inline C3DVector CScriptThing::GetHomePos() const {abort();}
inline bool CScriptThing::MsgIsHitBy(const CCharString&) const {abort();}
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString&) const {abort();}
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility,const CCharString&) const {abort();}
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString&) const {abort();}
inline CEntityScriptBase::~CEntityScriptBase() {++released;}
inline void CEntityScriptBase::Init(){abort();}
inline void CEntityScriptBase::OnInterrupted(){abort();}
inline void CEntityScriptBase::OnPredicateFail(){abort();}
inline void CEntityScriptBase::OnPersist(CPersistContext&){abort();}
inline CScriptBase* Entity::GetParentScript() const {return &ParentClass;}
static union {double align;unsigned char data[sizeof(Quest)];} parents[2];
static union {double align;unsigned char data[sizeof(CQ_SunnyvaleMasterData)];} master;
using NScript::CIsThingAlive;
namespace {
struct Interface { void** table; };
void* slots[896];
Interface game={slots};
Entity* subject;
CScriptThing* actor;
CCPPointerInfo* refs;
unsigned polls, frames, uses, predicates, stop, baseline;
void FABLE_FASTCALL advance(Interface* self, void*) {
    assert(self==&game && predicates==1 && ++frames<=64);
    assert(refs->RefCount==baseline);
}
void FABLE_FASTCALL usable(Interface* self, void*, const CScriptThing& handle, bool value) {
    assert(self==&game && &handle==actor && !value);
    assert(frames==1 && polls==1 && !uses++);
}
}
inline CIsThingAlive::~CIsThingAlive() {}
inline bool CIsThingAlive::operator()() const { abort(); }
inline NScript::CPredicateBase* CIsThingAlive::Clone() const { abort(); }
inline void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& predicate) {
    assert(this==subject && !predicates++ && !frames && !polls);
    assert(refs->RefCount==baseline+1);
}
inline bool CEntityScriptBase::IsActiveThreadTerminating() const {
    assert(this==subject && frames && refs->RefCount==baseline);
    return ++polls>=stop;
}
struct ScriptProbe {
    static void checkFixture() {
        Quest* parent=reinterpret_cast<Quest*>(parents[0].data);
        *reinterpret_cast<Interface**>(parents[0].data+0x40)=&game;
        CScriptThing source;
        source.PImp=CCountedPointer<CScriptThing>(new CScriptThing);
        Entity local(*parent,0,source);
        subject=&local;
        actor=&subject->Me;
        refs=actor->PImp.Info;
        baseline=refs->RefCount;
        assert(subject->GetParentScript()==parent);
        {
            CIsThingAlive condition(*actor);
            subject->SetPredicate(condition);
        }
        frames=stop=1;
        assert(subject->IsActiveThreadTerminating());
    }
    static void run(unsigned i) {
        Quest* parent=reinterpret_cast<Quest*>(parents[i&1].data);
        *reinterpret_cast<Interface**>(parents[i&1].data+0x40)=&game;
        CQ_SunnyvaleMasterData* data=(i&2)?reinterpret_cast<CQ_SunnyvaleMasterData*>(master.data):0;
        CScriptThing source;
        source.PImp=CCountedPointer<CScriptThing>(new CScriptThing);
        int before=released;
        {
            CCountedPointer<CEntityScriptBase> result=Entity::Alloc(*parent,data,source);
            subject=static_cast<Entity*>(result.Get());
            assert(subject && &subject->ParentClass==parent && subject->PMasterData==data);
            actor=&subject->Me;
            refs=actor->PImp.Info;
            baseline=source.PImp.GetReferenceCount();
            assert(baseline==2 && actor->PImp.Get()==source.PImp.Get());
            polls=frames=uses=predicates=0;
            stop=1+((i>>2)&1);
            subject->Entity::Main();
            assert(predicates==1 && source.PImp.GetReferenceCount()==baseline);
            assert(polls==1 && frames==1 && uses==stop-1);
        }
        assert(released==before+1 && source.PImp.GetReferenceCount()==1);
    }
};
int main() {
    slots[7]=reinterpret_cast<void*>(&advance);
    slots[447]=reinterpret_cast<void*>(&usable);
    ScriptProbe::checkFixture();
    for(unsigned i=0; i<4096; ++i) ScriptProbe::run(i);
    puts("00cdf430_TEST PASS 4096 cases");
    return 0;
}
