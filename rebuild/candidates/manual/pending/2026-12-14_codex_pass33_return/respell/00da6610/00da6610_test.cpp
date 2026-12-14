#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#ifdef FABLE_TEST_REAL_QUEUE
#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
#endif
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_MINION_LEAD_GUARD_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CSpawnedFuncBase.h"
struct InitProbe;
#define private private: friend struct ::InitProbe; private
#define protected protected: friend struct ::InitProbe; protected
#include "engine/CIsThingAlive.h"
#include "engine/CRGBColour.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CQ_MinionClifftopChaseScript.h"
#undef FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29

#undef private
#undef protected
#include "engine/CSpawnedFunc1.h"
typedef NScript::CQ_MinionClifftopChaseScript Parent;
typedef Parent::CGuardToLeadTheWay Entity;

static int destroyed;
CEntityScriptBase::~CEntityScriptBase() {++destroyed;}
#ifndef FABLE_TEST_REAL_QUEUE
void CEntityScriptBase::Init(){abort();}
void CEntityScriptBase::OnInterrupted(){abort();}
void CEntityScriptBase::OnPredicateFail(){abort();}
void CEntityScriptBase::OnPersist(CPersistContext&){abort();}

CScriptBase* Entity::GetParentScript() const {return &ParentClass;}
#endif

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
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
#endif

static int strings;
static const char* text(const CCharString& s) {return *reinterpret_cast<const char* const*>(&s);}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::CCharString(const CCharString& other):PStringData(other.PStringData){++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseClassNonCopyable::CBaseClassNonCopyable(){}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable(){}


#ifndef FABLE_TEST_REAL_QUEUE
void Entity::Main(){abort();}
inline bool CScriptThing::IsAlive() const {abort();}
inline bool CScriptThing::IsDead() const {abort();}
inline bool CScriptThing::MsgIsHitBy(const CCharString&) const {abort();}
inline CCharString CScriptThing::GetDataString() const {abort();}
#endif
inline CScriptThing::CScriptThing(){}
inline const C3DVector& CScriptThing::GetPos() const {abort();}
CScriptThing::CScriptThing(const CScriptThing& other):CBaseClass(other),PImp(other.PImp){}
inline CScriptThing::~CScriptThing(){}
using NScript::CQ_SunnyvaleMasterData;
static union {double align;unsigned char data[sizeof(Parent)];} parents[2];
static union {double align;unsigned char data[sizeof(CQ_SunnyvaleMasterData)];} master;
static void* slots[351];
static void** game[2]={slots,slots};
static int calls;
static const CScriptThing* actor;
static void FABLE_FASTCALL invoke(void* p,void*,const CScriptThing& t,const CCharString& n) {
    assert(p==game+(calls&1) && actor==&t && strings==1);
    assert(!strcmp(*reinterpret_cast<const char* const*>(&n),"HUD_ORB_GREEN_SMALL"));
    ++calls;
}
struct InitProbe {
    static void run(int mask) {
        int i=mask&1;
        Parent* parent=reinterpret_cast<Parent*>(parents[i].data);
        CGameScriptInterfaceBase* interfacePtr=reinterpret_cast<CGameScriptInterfaceBase*>(game+i);
        *reinterpret_cast<CGameScriptInterfaceBase**>(parents[i].data+0x40)=interfacePtr;
        CQ_SunnyvaleMasterData* data=(mask&2)?reinterpret_cast<CQ_SunnyvaleMasterData*>(master.data):0;
        CScriptThing source;
        if (mask&4)
            source.PImp=CCountedPointer<CScriptThing>(new CScriptThing);
        int before=destroyed;
        {
            CCountedPointer<CEntityScriptBase> result=Entity::Alloc(*parent,data,source);
            Entity* created=static_cast<Entity*>(result.Get());
            { CCharString temporary("check"); }
            slots[350]=(void*)invoke;
            actor=&created->Me;
            result.Get()->Init();
            assert(calls==mask+1 && strings==0);
            assert(created && created->GetParentScript()==parent && &created->ParentClass==parent);
            assert(created->PMasterData==data && &created->Game==interfacePtr);
            assert(created->Me.PImp.Get()==source.PImp.Get());
            if (mask&4) assert(source.PImp.GetReferenceCount()==2);
            assert(result.GetReferenceCount()==1);
            if (mask&8) {
                CCountedPointer<CEntityScriptBase> alias=result;
                assert(alias.GetReferenceCount()==2 && alias.Get()==created);
            }
            assert(result.GetReferenceCount()==1);
        }
        assert(destroyed==before+1);
        if (mask&4) assert(source.PImp.GetReferenceCount()==1);
    }
};
int main() {
    for(int i=0;i<16;++i)InitProbe::run(i);
    puts("00da6610_TEST PASS 16 marker callbacks, actor identities and releases");
    return 0;
}
