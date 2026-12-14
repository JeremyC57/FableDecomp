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
inline bool CScriptThing::MsgIsHitBy(const CCharString &name) const { return PImp->MsgIsHitBy(name); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { return false; }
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
#ifndef FABLE_TEST_WITH_ACTIVE
template<> inline CCountedPointer<CActiveEntityScriptBase> Binding::CreateActiveEntityScript(const CScriptThing&, FableNScriptUInt64){abort();}
#else
#include "engine/CActiveEntityScript.h"
typedef CActiveEntityScript<Quest> Active;
typedef CCountedPointer<CActiveEntityScriptBase> Result;
typedef CCountedPointer<CEntityScriptBase> Handle;
static int callbacks;
template<> inline void Active::SuspendableProcess(){ ++callbacks; }
inline void CActiveEntityScriptBase::OnInterrupted(){ abort(); }
inline void CActiveEntityScriptBase::OnPredicateFail(){ abort(); }
inline CActiveEntityScriptBase::CActiveEntityScriptBase(const CScriptThing& x,FableNScriptUInt64 id,unsigned long flags)
    : CSpawnedFuncBase(CCharString("Name"),1), Flags(flags), EntityUID(id), Entity(x) {}
#endif

#define ENTITY_ALLOC(name) inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Quest::name::Alloc(Quest&,CScriptDataBase*,const CScriptThing&){abort();}
ENTITY_ALLOC(CTC_GuardSpawnPoint)
ENTITY_ALLOC(CTC_BanditFollower)
ENTITY_ALLOC(CTC_BanditFighter)
ENTITY_ALLOC(CTC_Villager)
ENTITY_ALLOC(CIsAGuard)
#undef ENTITY_ALLOC
inline void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* ptr) {
    static const char* names[]={"TC_GuardSpawnPoint","TC_BanditFollower","TC_BanditFighter","TC_Villager","IsAGuard"};
    Binding::TAllocFunc callbacks[]={&Quest::CTC_GuardSpawnPoint::Alloc,&Quest::CTC_BanditFollower::Alloc,&Quest::CTC_BanditFighter::Alloc,&Quest::CTC_Villager::Alloc,&Quest::CIsAGuard::Alloc};
    Binding* b=static_cast<Binding*>(ptr);
    assert(this==quest && bindings<5 && !localPosts);
    assert(b->PParentScript==quest && b->Flags==0 && b->ClassAllocValid);
    assert(!strcmp(text(b->GetEntityScriptName()),names[bindings]) && b->ClassAllocFunc==callbacks[bindings]);
    ++bindings;
    delete b;
}
inline void CScriptBase::PostAddScriptedEntities() {
    assert(this==quest && bindings==5 && !localPosts); ++localPosts;
}
inline void Quest::WatchTimeLimit() { abort(); }
inline void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* ptr,const CCharString& name) {
    Spawn* task=static_cast<Spawn*>(ptr);
    assert(this==quest && posts==1 && !task->ID && !*text(name) && task->PClass==quest);
    if(spawned==0) { assert(task->Func==&Quest::WatchTimeLimit && !strcmp(text(task->Name),"WatchTimeLimit")); }
    else abort();
    ++spawned;
    delete task;
}

namespace {
int deactivated,screens,music,completed,beds,disabled,restored,guards,cutscenes;
int updates,counters,targets,reactivated;
bool south,sick,defend,engaged;
CCharString* guard;
void FABLE_FASTCALL advance(Interface*,void*) { assert(++frames<16); }
bool FABLE_FASTCALL region(Interface*,void*,const CCharString& s) {
    assert(!strcmp(text(s),"BarrowFields")); return frames>=delay;
}
void FABLE_FASTCALL deactivate(Interface*,void*,const CCharString& s,unsigned long value) {
    assert(value==0 && !strcmp(text(s),"V_SickChildBarrowFields") && !deactivated); ++deactivated;
}
void FABLE_FASTCALL later(Interface*,void*,const CCharString& s,unsigned long value) {
    assert(value==0 && !strcmp(text(s),"Quest") && completed==1); ++completed;
}
CScriptThing* FABLE_FASTCALL find(Interface*,void*,CScriptThing* out,const CCharString& s) {
    new(out) CScriptThing;
    if(!strcmp(text(s),"VILLAGE_BARROWFIELDS")) attach(*out,actors[0]);
    else { assert(!strcmp(text(s),"TC_BanditFollower")); attach(*out,actors[1]); }
    return out;
}
void FABLE_FASTCALL repopulate(Interface*,void*,const CScriptThing& x) {
    assert(deactivated && (void*)x.PImp.Data==actors);
}
void FABLE_FASTCALL opinion(Interface*,void*,const CScriptThing& x,const CCharString& s) {
    assert(&x==hero && !strcmp(text(s),"OPINION_SOURCE_VILLAGER_TRADER_CONFLICT_EVIL"));
}
void FABLE_FASTCALL unset(Interface*,void*,const CScriptThing& x,bool end) {
    assert(&x==hero && end && quest->MissionSucceeded);
}
void FABLE_FASTCALL crimes(Interface*,void*,bool ignore) {
    assert(ignore==(guards==0)); ++guards;
}
void FABLE_FASTCALL enable(Interface*,void*,const CScriptThing& x,bool on) {
    assert(!on && (void*)x.PImp.Data==actors);
}
void fill(Things& things,int count,int which) {
    assert(things.empty());
    if(!count) return;
    CScriptThing* first=static_cast<CScriptThing*>(::operator new(count*sizeof(CScriptThing)));
    CScriptThing* range[]={first,first+count,first+count};
    memcpy(&things,range,sizeof(range));
    for(int i=0;i<count;++i) { new(first+i) CScriptThing; attach(first[i],actors[which]); }
}
long FABLE_FASTCALL getBeds(Interface*,void*,const CCharString& name,Things& out) {
    assert(!strcmp(text(name),"OBJECT_BS_SLUM_BED_BROWN_01")); fill(out,beds,2); return beds;
}
void FABLE_FASTCALL usable(Interface*,void*,const CScriptThing& x,bool on) {
    assert((void*)x.PImp.Data==actors+2);
    if(on) { assert(quest->MissionSucceeded && restored<beds); ++restored; }
    else { assert(disabled<beds); ++disabled; }
}
CScriptThing* FABLE_FASTCALL nearest(Interface*,void*,CScriptThing* out,const CScriptThing& h,const CCharString& name) {
    assert(&h==hero && !strcmp(text(name),"TC_IntroCSHeroPos"));
    new(out) CScriptThing; attach(*out,actors[3]); return out;
}
CCharString* FABLE_FASTCALL entrance(Actor* a,void*,CCharString* out) {
    assert(a==actors+3); return new(out) CCharString(south ? "SOUTH" : "NORTH");
}
void FABLE_FASTCALL screen(Interface*,void*,const CCharString& name,bool show,bool mode) {
    assert(show && !mode && !strcmp(text(name),"Quest") && !quest->QuestStartScreened); ++screens;
}
void FABLE_FASTCALL fade(Interface*,void*) { assert(quest->QuestStartScreened && cutscenes==1); }
void FABLE_FASTCALL play(Interface*,void*,int track,bool x,bool y) {
    assert(!music && track==23 && !x && !y); ++music;
}
void FABLE_FASTCALL silence(Interface*,void*,bool on) { assert(!on && music==1); ++music; }
void FABLE_FASTCALL display(Interface*,void*,bool on) { assert(on && updates==2); }
long FABLE_FASTCALL add(Interface*,void*,const CCharString& icon,long limit,float fraction) {
    assert(!strcmp(text(icon),"HUD_QUEST_ICON_GUARD") && limit==25 && fraction==1.0f); return 73;
}
void FABLE_FASTCALL update(Interface*,void*,long id,long n,long max) {
    assert(id==73 && n==int(!counters && engaged) && max==-1); ++counters;
}
void FABLE_FASTCALL removeInfo(Interface*,void*,long id) { assert(id==73 && counters==1+int(engaged)); }
void FABLE_FASTCALL finish(Interface*,void*,const CCharString& s,bool ok,bool done,bool mode) {
    assert(!strcmp(text(s),"Quest") && ok && done && !mode && cutscenes==2 && !completed); ++completed;
}
bool FABLE_FASTCALL active(Interface*,void*,const CCharString& s) {
    assert(!strcmp(text(s),"V_SickChild")); return sick;
}
void FABLE_FASTCALL activate(Interface*,void*,const CCharString& s) {
    assert(sick && !strcmp(text(s),"V_SickChildBarrowFields")); ++reactivated;
}
void FABLE_FASTCALL range(Interface*,void*,CScriptThing x,float dist) {
    assert((void*)x.PImp.Data==actors+4 && dist==10.0f);
}
void FABLE_FASTCALL label(Interface*,void*,const CScriptThing& x,const CCharString& s) {
    assert((void*)x.PImp.Data==actors+4 && (!strcmp(text(s),"FACTION_MONSTERS") || !strcmp(text(s),"HUD_ORB_RED_SMALL")));
}
void FABLE_FASTCALL sleepPolicy(Interface*,void*,const CScriptThing& x,bool on) {
    assert(!on && (void*)x.PImp.Data==actors+4);
}
const CCharString& FABLE_FASTCALL identity(Actor* x,void*) { assert(x==actors+4); return *guard; }
bool FABLE_FASTCALL hit(Actor* x,void*,const CCharString& s) {
    assert(x==actors+4); return !strcmp(text(s),"SCRIPT_NAME_HERO") && defend;
}
void FABLE_FASTCALL target(Interface*,void*,const CScriptThing& x,const CScriptThing& y) {
    assert((void*)x.PImp.Data==actors+4 && &y==hero); ++targets;
}
}
inline bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& x,const CScriptThing& y,float distance) {
    assert((void*)x.PImp.Data==actors+4 && distance==10.0f); return (void*)y.PImp.Data==actors+4;
}
inline void Quest::UpdateLiveEnemies() {
    assert(this==quest && disabled==beds && updates<3); ++updates;
    NumberSpawned=engaged && updates<3 ? 24 : 25;
}
inline void Quest::PlayCutscene(CCharString scene) {
    const char* expected=cutscenes ? "CS_TRADERCON_EVIL_OUTRO" :
        south ? "CS_TRADERCON_EVIL_INTRO_SOUTH" : "CS_TRADERCON_EVIL_INTRO_NORTH";
    assert(this==quest && !strcmp(text(scene),expected)); ++cutscenes;
}

int main() {
#ifdef FABLE_TEST_WITH_ACTIVE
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
    {
        CScriptThing dummy;
        Active probe(dummy,0,quest,(Active::TFunc)0,0);
        probe.Active::SuspendableProcess();
    }
#endif
    requireActive(&CScriptBase::IsActiveThreadTerminating);
    requireActive(&CScriptBase::AddEntityScriptBinding);
    requireActive(&CScriptBase::PostAddScriptedEntities);
    requireActive(&CScriptBase::AddSpawnedFunction);
    {
        Binding b("",quest,&Quest::CTC_GuardSpawnPoint::Alloc,0);
        Spawn task("",0,quest,&Quest::WatchTimeLimit);
        CCharString empty,s("Quest"),copy(s);
        CScriptThing x,y; x=y;
    }
    interfaceTable[64]=(void*)post;
    interfaceTable[70]=(void*)player;
    interfaceTable[655]=(void*)current;
    requireActive(&Quest::UpdateLiveEnemies);
    requireActive(&Quest::PlayCutscene);
    requireActive(&IsDistanceBetweenThingsUnder);
    Things::iterator (Things::*eraseOne)(Things::iterator)=&Things::erase;
    requireActive(eraseOne);
    interfaceTable[7]=(void*)advance;
    interfaceTable[12]=(void*)region;
    interfaceTable[72]=(void*)find;
    interfaceTable[77]=(void*)nearest;
    interfaceTable[80]=(void*)getBeds;
    interfaceTable[134]=(void*)crimes;
    interfaceTable[276]=(void*)activate;
    interfaceTable[280]=(void*)deactivate;
    interfaceTable[281]=(void*)later;
    interfaceTable[284]=(void*)active;
    interfaceTable[288]=(void*)finish;
    interfaceTable[309]=(void*)screen;
    interfaceTable[321]=(void*)display;
    interfaceTable[327]=(void*)add;
    interfaceTable[335]=(void*)update;
    interfaceTable[338]=(void*)removeInfo;
    interfaceTable[350]=(void*)label;
    interfaceTable[374]=(void*)fade;
    interfaceTable[443]=(void*)enable;
    interfaceTable[447]=(void*)usable;
    interfaceTable[451]=(void*)target;
    interfaceTable[593]=(void*)sleepPolicy;
    interfaceTable[601]=(void*)label;
    interfaceTable[622]=(void*)opinion;
    interfaceTable[623]=(void*)unset;
    interfaceTable[696]=(void*)play;
    interfaceTable[697]=(void*)silence;
    interfaceTable[754]=(void*)repopulate;
    interfaceTable[817]=(void*)range;
    actorTable[1]=(void*)identity;
    actorTable[3]=(void*)entrance;
    actorTable[21]=(void*)hit;
    CScriptThing h;
    hero=&h;
    CCharString g("IsAGuard");
    guard=&g;
    int results=0,baseline=strings;
    for(int i=0;i<4096;++i) {
        memset(&script,0,sizeof(script));
        *reinterpret_cast<void**>(script.bytes+0x40)=&game;
        steps=bindings=localPosts=posts=spawned=frames=0;
        deactivated=screens=music=completed=disabled=restored=guards=cutscenes=0;
        updates=counters=targets=reactivated=0;
        south=(i&1)!=0;
        bool seen=quest->QuestStartScreened=(i&2)!=0;
        sick=(i&4)!=0;
        defend=(i&8)!=0;
        engaged=(i&16)!=0;
        int count=(i/32)%3;
        beds=(i/96)%4;
        delay=(i/13)%4;
        stop=(i&512) ? 1+i%32 : 120;
        new(&quest->AllCreatures) Things;
        fill(quest->AllCreatures,count,4);
        quest->Quest::Main();
        quest->AllCreatures.~Things();
        assert(strings==baseline && posts==1);
        for(int j=0;j<5;++j) assert(actors[j].refs.RefCount==1);
        if(steps==stop) { assert(completed<2); continue; }
        ++results;
        assert(completed==2 && quest->MissionSucceeded && quest->QuestStartScreened);
        assert(guards==2 && music==2 && deactivated && spawned==1 && screens==int(!seen));
        assert(disabled==beds && restored==beds && reactivated==int(sick));
        assert(quest->InitialNumberInRegion==count && counters==1+int(engaged));
        assert(targets==(defend && engaged ? count*count : 0));
    }
    assert(results>=2048 && results<4096);
    printf("00df6010_TEST PASS 4096 TraderConflictEvil Main cases (%d complete)\n",results);
}
