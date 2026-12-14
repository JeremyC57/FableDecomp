#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/EScriptAIPriority.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_TraderConflictEvilScript.h"
#include "engine/CEntityScriptBinding.h"
#include "engine/CActiveEntityScript.h"
#include "engine/CSpawnedFunc.h"
#include "engine/fable_script_distance.h"

#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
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

typedef NScript::CQ_TraderConflictEvilScript Quest;
typedef CEntityScriptBinding<Quest> Binding;
typedef CSpawnedFunc<Quest> Spawn;
typedef std::vector<CScriptThing> Things;
namespace {
union Image { double alignment; unsigned char bytes[sizeof(Quest)]; } script;
void* interfaceTable[920];
void* actorTable[920];
struct Interface { void** table; } game={interfaceTable};
struct Actor {
    void** table; int state; CCPPointerInfo refs;
    Actor():table(0),state(0),refs(1,0,0) { refs.Data=this; }
} actors[8];
struct Text { const char* value; unsigned long length, capacity, padding[2]; };

Text dictionary[]={{"BarrowFields",12},
    {"CREATURE_OAKVALE_VILLAGER_MALE_FAKE_SHOPKEEPER",46},
    {"CREATURE_OAKVALE_VILLAGER_MALE_SHOPKEEPER",41},
    {"CS_TRADERCON_EVIL_INTRO_NORTH",29},
    {"CS_TRADERCON_EVIL_INTRO_SOUTH",29},
    {"CS_TRADERCON_EVIL_OUTRO",23},
    {"FACTION_MONSTERS",16},
    {"HUD_ORB_RED_SMALL",17},
    {"HUD_QUEST_ICON_GUARD",20},
    {"IsAGuard",8},
    {"NORTH",5},
    {"Name",4},
    {"OBJECT_BS_SLUM_BED_BROWN_01",27},
    {"OPINION_SOURCE_VILLAGER_TRADER_CONFLICT_EVIL",44},
    {"Quest",5},
    {"SCRIPT_NAME_HERO",16},
    {"SG_MINION_HAWKING_FROM_STALL",28},
    {"SG_MINION_SLEEP",15},
    {"SG_OPEN_AND_CLOSE_SHOP",22},
    {"SG_SELL_TO_BUYER",16},
    {"SG_SETUP_WARES",14},
    {"SOUTH",5},
    {"TC_BanditFighter",16},
    {"TC_BanditFollower",17},
    {"TC_GuardSpawnPoint",18},
    {"TC_IntroCSHeroPos",17},
    {"TC_Villager",11},
    {"VILLAGE_BARROWFIELDS",20},
    {"V_SickChild",11},
    {"V_SickChildBarrowFields",23},
    {"WatchTimeLimit",14},
    {"Wrong",5}};

Quest* quest=reinterpret_cast<Quest*>(script.bytes);
int strings,steps,stop,bindings,localPosts,posts,spawned,frames,delay;
CScriptThing* hero;
const char* text(const CCharString& s) {
    const Text* p=0; memcpy(&p,&s,sizeof(p)); return p ? p->value : "";
}
void attach(CScriptThing& handle,Actor& actor) {
    actor.table=actorTable;
    handle.PImp.Data=reinterpret_cast<CScriptThing*>(&actor);
    handle.PImp.Info=&actor.refs;
    ++actor.refs.RefCount;
}

CScriptThing& FABLE_FASTCALL player(Interface*,void*) { return *hero; }
void FABLE_FASTCALL post(Interface* g,void*) {
    assert(g==&game && localPosts==1 && !posts); ++posts;
}
CCharString* FABLE_FASTCALL current(Interface*,void*,CCharString* out) {
    return new(out) CCharString("Quest");
}
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CCharString::CCharString():PStringData(0) { ++strings; }
inline CCharString::CCharString(const CCharString& other):PStringData(other.PStringData) { ++strings; }
inline CCharString::CCharString(const char* text,long length):PStringData(0) {
    assert(length==-1);
    if (!*text) { ++strings; return; }
    for(int i=0;i<32;++i)
        if(!strcmp(text,dictionary[i].value)) PStringData=reinterpret_cast<CCharStringData*>(&dictionary[i]);
    assert(PStringData);
    ++strings;
}
inline CCharString::~CCharString() { assert(strings>0); --strings; }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
CCharString CScriptThing::NullString;
#endif

inline bool CScriptBase::IsActiveThreadTerminating() {
    assert((void*)this==script.bytes && steps<128);
    return ++steps>=stop;
}
template<class T> static void requireActive(T fn) { assert(fn!=0); }
inline CBaseClassNonCopyable::CBaseClassNonCopyable(){}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
inline CASuspendableProcess::CASuspendableProcess(bool,long,float){}
inline CASuspendableProcess::~CASuspendableProcess(){}
inline void CASuspendableProcess::SuspendableProcess(){abort();}
inline CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool b,long l,float f):CASuspendableProcess(b,l,f){}
inline CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread(){}
inline void CSuspendableProcessMicrothread::RunSuspendableProcess(){abort();}
inline bool CSuspendableProcessMicrothread::SuspendSuspendableProcess(){abort();}
inline void CSuspendableProcessMicrothread::Restart(){abort();}
inline CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& n,unsigned long i)
    :CSuspendableProcessMicrothread(false,0,0),ID(i),Name(n),AssociatedRegionName(""){}
inline void CSpawnedFuncBase::OnPredicateFail(){abort();}
inline void CSpawnedFuncBase::OnInterrupted(){abort();}

typedef CActiveEntityScript<Quest> Active;
typedef CCountedPointer<CActiveEntityScriptBase> Result;
typedef CCountedPointer<CEntityScriptBase> Handle;
namespace {
int allocated,initialized;
CScriptThing* expected;
CScriptDataBase* master;
struct Request : Binding {
    Request(TAllocFunc alloc,unsigned long flags):Binding("Name",quest,alloc,flags){}
    Result invoke(const CScriptThing& x,FableNScriptUInt64 id) {
        return Binding::CreateActiveEntityScript(x,id);
    }
};
void FABLE_FASTCALL start(Actor* self,void*) { assert(self==actors+1); ++initialized; }
Handle FABLE_FASTCALL allocate(Quest& parent,CScriptDataBase* data,const CScriptThing& x) {
    assert(&parent==quest && master==data && &x==expected);
    ++allocated;
    Handle result;
    result.Data=reinterpret_cast<CEntityScriptBase*>(actors+1);
    result.Info=&actors[1].refs;
    ++result.Info->RefCount;
    return result;
}
}
static int callbacks;
template<> inline void Active::SuspendableProcess(){ ++callbacks; }
inline void CActiveEntityScriptBase::OnInterrupted(){ abort(); }
inline void CActiveEntityScriptBase::OnPredicateFail(){ abort(); }
inline CActiveEntityScriptBase::CActiveEntityScriptBase(const CScriptThing& x,FableNScriptUInt64 id,unsigned long flags)
    : CSpawnedFuncBase(CCharString("Name"),1), Flags(flags), EntityUID(id), Entity(x) {}
int main() {
    requireActive(&Handle::ShareData);
    {
        Result empty((CActiveEntityScriptBase*)0);
        CScriptThing dummy;
        CScriptThing copy(dummy);
        struct Probe : CActiveEntityScriptBase {
            Probe(const CScriptThing& s):CActiveEntityScriptBase(s,0,0) {}
            virtual void SuspendableProcess() { abort(); }
        } probe(dummy);
    }
    master=reinterpret_cast<CScriptDataBase*>(actors+2);
    *reinterpret_cast<CScriptDataBase**>(script.bytes+0x44)=master;
    actors[1].table=actorTable;
    actorTable[2]=(void*)start;
    CScriptThing subject;
    attach(subject,actors[0]);
    expected=&subject;
    int baseline=strings;
    for(unsigned long i=0;i<4096;++i) {
        allocated=initialized=0;
        bool useClass=(i&1)!=0;
        unsigned long flags=i*53;
        FableNScriptUInt64 id=(FableNScriptUInt64(i+1)<<32) | (flags+7);
        {
            Request binding(allocate,flags);
            binding.ClassAllocValid=useClass;
            binding.Func=0;
            Result result=binding.invoke(subject,id);
            Active* object=static_cast<Active*>(result.Data);
            assert(object && result.Info && result.Info->RefCount==1);
            object->Active::SuspendableProcess();
            assert(callbacks==int(i+1));
            assert(object->EntityUID==id && object->Flags==flags && object->PParentScript==quest);
            assert(object->Entity.PImp.Data==subject.PImp.Data && actors[0].refs.RefCount==3);
            assert(allocated==int(useClass) && initialized==allocated);
            if(useClass) {
                assert((void*)object->PEntityScript.Data==actors+1);
                assert(object->PEntityScript.Info==&actors[1].refs && actors[1].refs.RefCount==2);
            } else assert(!object->Func && !object->PEntityScript.Data && !object->PEntityScript.Info);
        }
        assert(actors[0].refs.RefCount==2 && actors[1].refs.RefCount==1 && strings==baseline);
    }
    printf("00df99f0_TEST PASS 4096 active entity allocations and virtual deletions\n");
}
