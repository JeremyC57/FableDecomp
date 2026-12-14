#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <new>
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#endif
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_SCRIPT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSCRIPTBASE_GETPACTIVETHREAD_INLINE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_SCRIPTFRAMES_INLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_EVENTS
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
#define FABLE_RETAIL_EVENT_ORIGINATORS_PASS33
#include "fable_compiler.h"
#include <string.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptThing.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptBase.h"
struct Fixture;
#define private private: friend struct ::Fixture; private
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#undef private
#include "engine/CQuestManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/NEntityEvents_CEventTriggered.h"

#include "engine/TRet.h"
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
inline CCharString CScriptThing::GetDataString() const {
    if (PImp.IsNull()) return NullString;
    return PImp->GetDataString();
}
#endif
// Unused script slots are supplied only in the isolated test.
#ifndef FABLE_TEST_WITH_SCRIPT_SLOTS
inline void CScriptThing::DecrementScriptCounter() { abort(); }
inline bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
inline float CScriptThing::GetAngleXY() const { abort(); }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
inline CCharString CScriptThing::GetCurrentMapName() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_STRING_OWNERS
inline CCharString CScriptThing::GetDefName() const { return PImp.Data ? PImp.Data->GetDefName() : NullString; }
#endif
inline C3DVector CScriptThing::GetFocalPos() const { abort(); }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
inline CCharString CScriptThing::GetHomeMapName() const { abort(); }
#endif
inline C3DVector CScriptThing::GetHomePos() const { abort(); }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
inline const CCharString& CScriptThing::GetName() const { return PImp.Data ? PImp.Data->GetName() : NullString; }
#endif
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
inline bool CScriptThing::IsNull() const { return !PImp.Data || PImp.Data->IsNull(); }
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

inline const C3DVector& CScriptThing::GetPos() const { abort(); }
#endif

#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif


template<> CCountedPointer<CQuestManager> CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass=CCountedPointer<CQuestManager>();
struct Fixture {
    static void select(CQuestManager* manager) {
        CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass.Data=manager;
    }
};
namespace {
template<class T> union Image {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(bytes); }
};
Image<CThing> target,source;
Image<CGameScriptThing> handle;
Image<CQuestManager> manager;
Image<CQuestManager::CActiveQuest> active;
Image<CScriptBase> script;
Image<CSpawnedFuncBase> thread;
Image<CTCEntityEvents> events;
struct Link { Link* next; Link* previous; void* data; void* refs; };
struct Message { void** slots; long frame; void* base; void* origin; };
struct Text { const char* value; unsigned long length,capacity,padding[2]; };
Text dictionary[]={{"NAME",4},{"NOME",4},{"LONGER",6}};
int strings,reads,expectedType;
bool valid,targetExists,liveScript;
const CCharString* originName;
void* actorTable[79];
struct Actor { void** slots; long state; CCPPointerInfo refs; Actor():slots(actorTable),state(0),refs(1,0,0) { refs.Data=this; } } actor;
const CCharString& FABLE_FASTCALL getName(Actor* self,void*) {
    assert(self==&actor); ++reads; return *originName;
}
long FABLE_FASTCALL typeOf(Message* self,void*) {
    return self->slots[0] ? expectedType : 9;
}
}
#include "engine/CBaseObjectPointer.h"
#ifndef FABLE_TEST_WITH_EVENT_OWNERS
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    if((void*)this==handle.bytes+12) return targetExists ? target.get() : 0;
    return valid ? source.get() : 0;
}
inline CScriptThing CThing::GetScriptThing() const {
    assert(this==source.get());
#else
class CGameScriptThingManager {
public:
    CScriptThing CreateScriptThing(const CThing&);
};
CGameScriptThingManager factory;
inline CScriptThing CGameScriptThingManager::CreateScriptThing(const CThing& origin) {
    assert(this==&factory && &origin==source.get());
#endif
    CScriptThing result;
    if(liveScript) {
        result.PImp.Data=reinterpret_cast<CScriptThing*>(&actor);
        result.PImp.Info=&actor.refs;
        ++actor.refs.RefCount;
    }
    return result;
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CCharString::CCharString():PStringData(0) { ++strings; }
inline CCharString::CCharString(const CCharString& other):PStringData(other.PStringData) { ++strings; }
inline CCharString::CCharString(const char* text,long length):PStringData(0) {
    assert(length==-1);
    if (!*text) { ++strings; return; }
    for(int i=0;i<3;++i)
        if(!strcmp(text,dictionary[i].value)) PStringData=reinterpret_cast<CCharStringData*>(&dictionary[i]);
    assert(PStringData);
    ++strings;
}
inline CCharString::~CCharString() { assert(strings>0); --strings; }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
CCharString CScriptThing::NullString;
#endif


template<class T> void require(T value) { assert(value!=0); }
int main() {
#ifdef FABLE_TEST_WITH_EVENT_OWNERS
    require(&CGameScriptThingManager::CreateScriptThing);
    *reinterpret_cast<CGameScriptThingManager**>(manager.bytes+4)=&factory;
    CBaseObjectPointer targetRecord={target.get(),2}, sourceRecord={source.get(),2};
#else
    require(&CBaseIntelligentPointer::GetPItem);
    require(&CThing::GetScriptThing);
#endif
    { CCharString x("NAME"),y(x); assert(!strcmp("NAME","NAME")); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
    { CCharString x("NAME"); assert(x=="NAME"); }
#endif
    actorTable[1]=(void*)getName;
    Fixture::select(manager.get());
    *reinterpret_cast<CScriptBase**>(active.bytes+8)=script.get();
    *reinterpret_cast<CSpawnedFuncBase**>(script.bytes+0x2c)=thread.get();
    long frameRange[2]={100,103};
    memcpy(thread.bytes+0x18,frameRange,sizeof(frameRange));
    typedef std::pair<ETCInterfaceType,CTCBase*> Entry;
    Entry data[3];
    data[0].first=TCI_PHYSICS; data[1].first=TCI_ENTITY_EVENTS; data[1].second=events.get();
    data[2].first=(ETCInterfaceType)70;
    Entry** map=reinterpret_cast<Entry**>(target.bytes+0x44);
    map[0]=data; map[1]=map[2]=data+3;
    Link end={},prior={},node={};
    *reinterpret_cast<Link**>(events.bytes+12)=&end;
    void* correct[]={&node,(void*)typeOf};
    void* other[]={0,(void*)typeOf};
    Message message={correct,101},skip={other,101};
    end.previous=&node; prior.previous=&end; prior.next=&node; prior.data=&skip;
    node.next=&end; node.previous=&prior; node.data=&message;
    expectedType=7;
    int baseline=strings,matched=0;
    for (int i=0;i<8192;++i) {
        int state=i%13;
        targetExists=state!=0;
        target.bytes[0x91]=state==1;
        target.bytes[0x28]=state==2 ? 0 : 4;
        *reinterpret_cast<CQuestManager::CActiveQuest**>(manager.bytes+0x88)=state==3 ? 0 : active.get();
        *reinterpret_cast<CScriptBase**>(active.bytes+8)=state==4 ? 0 : script.get();
        end.next=state==5 ? &end : &prior;
        message.slots=state==6 ? other : correct;
        valid=state!=7;
#ifdef FABLE_TEST_WITH_EVENT_OWNERS
        *reinterpret_cast<CBaseObjectPointer**>(handle.bytes+16)=targetExists ? &targetRecord : 0;
        message.origin=valid ? &sourceRecord : 0;
#endif
        liveScript=state!=8;
        message.frame=99+i/13%6;
        int variant=i/78%5;
        reads=0;
        {
            CCharString origin("NAME");
            originName=&origin;
            const CCharString query(variant==0 ? "" : dictionary[(variant-1)%3].value);
            const CCharString& wanted=variant==4 ? origin : query;
            bool got=handle.get()->CGameScriptThing::MsgIsTriggeredBy(wanted);
            bool reaches=state>=8 && message.frame>100 && message.frame<=103;
            bool expected=reaches && (!variant || (liveScript && (variant==1 || variant==4)));
            assert(got==expected);
            assert(reads==int(reaches && liveScript && variant!=0));
            if(got) ++matched;
        }
        assert(strings==baseline && actor.refs.RefCount==1);
    }
    Fixture::select(0);
    assert(matched>300);
    printf("008d0c50_TEST PASS (8192 cases, %d matched)\n",matched);
    return 0;
}
