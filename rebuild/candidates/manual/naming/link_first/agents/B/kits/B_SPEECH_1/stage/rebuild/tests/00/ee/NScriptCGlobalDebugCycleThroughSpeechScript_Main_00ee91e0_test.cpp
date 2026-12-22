#define FABLE_TEST_WITH_MARKER
#define FABLE_TEST_TROPHY_PAIR_PASS33
#define FABLE_TEST_LINK_SUBJECT
#include <new>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_SPEECH_SET_CLEANUP_PASS31
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#ifdef FABLE_TEST_WITH_SPEECH_CTOR
#define FABLE_RETAIL_SPEECH_CTOR_DECL26
#endif

#define FABLE_RETAIL_SPEECH_EXPAND_INCREMENT26
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#include "fable_compiler.h"
#define FABLE_RETAIL_LEVEL_NOMASTER_ORIGINAL_REFERENCE_PASS29
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT

#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_EMPTY
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"
#include "engine/fable_script_text.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_map.h"
#include "engine/CGlobal_DebugCycleThroughSpeechScript.h"
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"

#ifdef FABLE_TEST_WITH_THREAD_OWNER
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CSpawnedFuncBase.h"
static union ThreadStorage {double align;unsigned char data[sizeof(CSpawnedFuncBase)];} storage;
static CSpawnedFuncBase* active=reinterpret_cast<CSpawnedFuncBase*>(storage.data);
#endif

#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/CSpawnedFunc.h"
#include "engine/CEntityScriptBinding.h"

#include "engine/CV_TrophyDealerScript.h"
typedef NScript::CGlobal_DebugCycleThroughSpeechScript Script;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
namespace {
struct Node { unsigned char color; unsigned char unused[3]; Node* parent; Node* left; Node* right; unsigned long value; };
struct Tree { Node* head; unsigned long count; };
struct Thing { void** methods; void* implementation; void* info; };
struct Game { void** methods; };
struct Quest { char base[0x40]; Game* game; void* master; };
static Game game;
static Quest quest;
static CScriptBase* currentOwner;
static Thing hero;
static bool live;
static int requested, cancelAt, ticks, waits, heroCalls, setCalls, cameraOn, cameraOff, started, ended, frames, announced, spoken, deactivated, conversions;
static Handle* speaker;
static unsigned long ids[3] = { 7, 43, 89 };
static int expectedWait;
static void check(bool x) { if (!x) { puts("speech fixture assertion failed"); exit(2); } }

static void unreachable() { abort(); }
static Thing* __fastcall getHero(Game* p,void*) {check(p==&game);++heroCalls;return &hero;}
static bool __fastcall isAlive(void* p,void*) {check(p==hero.implementation);return live;}
static void __fastcall fillSet(Game* p,void*,Tree* tree) {
    check(p==&game && tree->count==0 && tree->head);
    Node* head=tree->head;
    check(!head->color && head->parent==0 && head->left==head && head->right==head);
    ++setCalls;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    active->StopRunning=cancelAt==2;
#endif
    if (!requested) return;
    Node* n[3];
    for (int i=0;i<requested;++i) {n[i]=(Node*)malloc(sizeof(Node)); n[i]->parent=head;n[i]->left=n[i]->right=0;n[i]->value=ids[i];n[i]->color=0;}
    head->left=n[0]; head->right=n[requested-1]; head->parent=n[requested/2];head->parent->color=1;
    if (requested==3) {n[1]->left=n[0]; n[1]->right=n[2]; n[0]->parent=n[1]; n[2]->parent=n[1];}
    tree->count=requested;
}
static void __fastcall fixCamera(Game* p,void*,bool on) {check(p==&game);if(on)++cameraOn;else ++cameraOff;}
static void __fastcall startEntity(Game* p,void*,const Thing* target,void* handle,int priority) {check(p==&game && target->implementation==hero.implementation && handle && priority==4);speaker=static_cast<Handle*>(handle);++started;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    active->StopRunning=cancelAt==3;
#endif
}
static void __fastcall title(Game* p,void*,unsigned long* msg,float seconds,bool show) {check(p==&game && seconds==0 && show && announced<requested && ! *msg && conversions==announced+1);++announced;}
static void __fastcall frame(Game* p,void*) {check(p==&game);++frames;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    active->StopRunning=cancelAt==frames+3;
#endif
}
static void* __fastcall questName(Game* p,void*,unsigned long* out) {check(p==&game);*out=0x121212;return out;}
static void __fastcall endQuest(Game* p,void*,const unsigned long* name,long when) {check(p==&game && *name==0x121212 && !when);++deactivated;}

}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
template std::_Rb_tree<unsigned long,unsigned long,std::_Identity<unsigned long>,std::less<unsigned long>,std::allocator<unsigned long> >::_Rb_tree(const std::less<unsigned long>&, const std::allocator<unsigned long>&);
#endif
inline CBaseObject::CBaseObject() : IntelligentPointer(0) {}
inline CBaseObject::~CBaseObject() { ++ended; }
inline void CBaseObject::Validate() const { abort(); }
inline CCharString::CCharString() : PStringData(0) {}
inline CCharString::~CCharString() {}
inline CCharString FABLE_FASTCALL GFIntToCharString(long n) {
    check(conversions==announced && n==ids[announced]);
    ++conversions;
    return CCharString();
}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating() {
    check((void*)this==&quest || this==currentOwner);
    return ++ticks==cancelAt;
}
#endif
inline void Handle::FollowThing(const CScriptThing&,float,bool) { abort(); }
inline void Handle::Speak(const CScriptThing& target,unsigned long id,ETextGroupSelectionMethod mode,bool a,bool b,bool c) {
    check(this==speaker && &target==(void*)&hero && spoken<requested && id==ids[spoken]);
    check(announced==spoken+1 && !mode && !a && b && !c && !expectedWait);
    ++spoken;
    expectedWait=waits;
}
inline bool Handle::IsPerformingScriptTask() const {
    check(this==speaker);
    if (!expectedWait) return false;
    --expectedWait;
    return true;
}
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
inline bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
inline CCharString CScriptThing::GetDataString() const { abort(); }
inline const C3DVector& CScriptThing::GetPos() const { abort(); }
#endif

inline void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector&, float, EScriptEntityMoveType, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { abort(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
inline CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, const char*, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing&, const char*, const CCharString&, const CCharString&,
                                 const CCharString&, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing&, const CCharString&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(const CCharString&, bool, bool, bool, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString&, bool, bool, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString&, long, bool, bool, bool, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing&, EScriptEntityMoveType, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() { abort(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Wait(float) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Validate() const { abort(); }


// The message loop takes no ownership of the script host. This driver
// supplies lifecycle and registration calls for unused host slots only.
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CScriptBase::CScriptBase() {}
inline CScriptBase::~CScriptBase() {}
inline void CScriptBase::Main() {}
inline void CScriptBase::Init() {}
inline void CScriptBase::RegisterMain() {}
inline void CScriptBase::OnPersist(CPersistContext&) {}
inline void Script::RegisterMain() {}
inline void Script::Init() {}

#ifdef FABLE_TEST_WITH_MARKER
namespace {
int guild, witch, checks, marked, removed;
const CScriptThing* marker;
const char* value(const CCharString& text)
{
    return *reinterpret_cast<const char* const*>(&text);
}
static bool __fastcall region(Game* g,void*,const CCharString& name)
{
    check(g==&game);
    ++checks;
    if(!strcmp(value(name),"HeroGuildComplexInside"))return !guild--;
    check(!strcmp(value(name),"Witchwood1"));
    return !witch--;
}
static void* __fastcall locate(Game* g,void*,void* out,const CCharString& name)
{
    check(g==&game&&!strcmp(value(name),"HERO_GUILD_TELEPORT_MARKER"));
#ifdef FABLE_TEST_WITH_SCRIPT_PORTS
    marker=new (out) CScriptThing(*reinterpret_cast<const CScriptThing*>(&hero));
#else
    // The actor test record has no counted payload. The caller supplies the storage.
    marker=reinterpret_cast<CScriptThing*>(new (out) Thing(hero));
#endif
    return out;
}
static void __fastcall add(Game* g,void*,const CScriptThing& p,const CCharString& icon)
{
    check(g==&game && marker==&p && !marked && !strcmp(value(icon),"HUD_ORB_QUEST_CORE"));
    ++marked;
}
static void __fastcall removeMarker(Game* g,void*,const CScriptThing& p)
{
    check(g==&game && marker==&p && marked==1 && !removed);
    ++removed;
}
}
inline CCharString::CCharString(const char* text,long n):PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(text)))
{
    check(n==-1);
}
static void exerciseMarker(void** funcs)
{
    funcs[12]=(void*)&region;funcs[72]=(void*)&locate;
    funcs[350]=(void*)&add;funcs[352]=(void*)&removeMarker;
    CCharString test("test");check(!strcmp(value(test),"test"));
    for(unsigned j=0;j<4096;++j){
        guild=j%7;witch=(j/7)%5;checks=marked=removed=ticks=frames=cancelAt=0;marker=0;
        int expected=guild+witch;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
        active->StopRunning=false;
        reinterpret_cast<CScriptBase*>(&quest)->PActiveThread=active;
#endif
        reinterpret_cast<NScript::CV_TrophyDealerScript*>(&quest)->HilightGuildTeleporter();
        check(marker&&checks==expected+2 && frames==expected && marked==1 && removed==1);
    }
    puts("00ee71a0_TEST PASS 4096 marker lifetimes");
}
#endif

typedef NScript::CV_TrophyDealerScript Trophy;
typedef CEntityScriptBinding<Trophy> Binding;
typedef CSpawnedFunc<Trophy> Spawn;
namespace {
int stage, regions, objectives, launches;
CSpawnedFuncBase* pending;
static bool __fastcall trophyRegion(Game* g,void*,const CCharString& name)
{
    check(g==&game && stage==7 && !strcmp(value(name),"Witchwood1"));
    ++regions;
    return !witch--;
}
static void __fastcall generators(Game* g,void*,const CCharString& name,bool enabled)
{
    check(g==&game && !enabled && stage==0 && !strcmp(value(name),"Witchwood2"));++stage;
}
static void __fastcall posted(Game* g,void*)
{
    check(g==&game && stage==4);++stage;
}
static void __fastcall activate(Game* g,void*,const CCharString& name)
{
    check(g==&game && stage==5 && !strcmp(value(name),"V_SingingStones"));++stage;
}
static void __fastcall objective(Game* g,void*,const CCharString& questName,const CCharString& text,const CCharString& region,const CCharString& extra)
{
    check(g==&game && stage==7 && *reinterpret_cast<const unsigned long*>(&questName)==0x121212);
    check(!strcmp(value(text),"TEXT_QUEST_FIND_TROPHY_DEALER_OBJECTIVE_02"));
    check(!strcmp(value(region),"Witchwood2") && !*value(extra));
    ++objectives;++stage;
}
static void __fastcall kickoff(Game* g,void*,const CCharString& name,bool start,bool resume)
{
    check(g==&game && stage==8 && start && !resume && !strcmp(value(name),"V_TrophyDealer"));
    ++launches;++stage;
}
}
inline CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData) {}
inline CASuspendableProcess::CASuspendableProcess(bool running,long,float):Running(running),StopRunning(false){}
inline CASuspendableProcess::~CASuspendableProcess() {}
inline void CASuspendableProcess::SuspendableProcess() {abort();}
inline CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool running,long size,float dt)
    : CASuspendableProcess(running,size,dt) {}
inline CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread() {}
inline void CSuspendableProcessMicrothread::RunSuspendableProcess() {abort();}
inline bool CSuspendableProcessMicrothread::SuspendSuspendableProcess() {abort();}
inline void CSuspendableProcessMicrothread::Restart() {abort();}
inline CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& name,unsigned long id)
    : CSuspendableProcessMicrothread(true,64,0.1f), ID(id), Name(name) {}
inline CSpawnedFuncBase::~CSpawnedFuncBase() {}
inline void CSpawnedFuncBase::OnPredicateFail() {abort();}
inline void CSpawnedFuncBase::OnInterrupted() {abort();}
inline void Trophy::RegisterMain() {}
inline void Trophy::Init() {}
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Trophy::CTrophyDealerInCave::Alloc(Trophy&, CScriptDataBase*, const CScriptThing&) {abort();}
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Trophy::CDemonDoorFace::Alloc(Trophy&, CScriptDataBase*, const CScriptThing&) {abort();}
template<class T> inline CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<T>::CreateActiveEntityScript(const CScriptThing&, FableNScriptUInt64)
{
    abort();
}
template CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<Trophy>::CreateActiveEntityScript(const CScriptThing&, FableNScriptUInt64);
inline void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* base)
{
    Binding* item=static_cast<Binding*>(base);
    check(this==currentOwner && (stage==1 || stage==2));
    check(item->PParentScript==this && item->ClassAllocValid && item->Flags==0);
    check(item->ClassAllocFunc==(stage==1 ? &Trophy::CTrophyDealerInCave::Alloc : &Trophy::CDemonDoorFace::Alloc));
    check(!strcmp(value(base->GetEntityScriptName()),stage==1?"TrophyDealerInCave":"DemonDoorFace"));
    ++stage;
    delete item;
}
inline void CScriptBase::PostAddScriptedEntities()
{
    check(this==currentOwner && stage==3);++stage;
}
inline void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* function,const CCharString& name)
{
    check(this==currentOwner && stage==6 && !pending && !*value(name));
    Spawn* spawned=static_cast<Spawn*>(function);
    check(spawned->PClass==this && spawned->Func==&Trophy::HilightGuildTeleporter);
    check(spawned->ID==0 && !strcmp(value(spawned->Name),"HilightGuildTeleporter"));
    pending=function;++stage;
}
static void exerciseTrophy(void** gi)
{
    gi[12]=(void*)&trophyRegion;gi[64]=(void*)&posted;gi[558]=(void*)&generators;
    gi[278]=(void*)&activate;gi[296]=(void*)&objective;gi[309]=(void*)&kickoff;
    CGameScriptInterfaceBase& iface=*reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    CScriptBase* speech=Script::Alloc(0,iface);
    check(speech && reinterpret_cast<Quest*>(speech)->game==&game);
    delete speech;
    CCharString probe("probe");
    { CSpawnedFuncBase temp(probe, 0); check(!strcmp(value(temp.Name),"probe")); }
    // Keep the service definitions available to the separately compiled script calls.
    void (CScriptBase::*bind)(CEntityScriptBindingBase*)=&CScriptBase::AddEntityScriptBinding;
    void (CScriptBase::*post)()=&CScriptBase::PostAddScriptedEntities;
    void (CScriptBase::*spawn)(CSpawnedFuncBase*,const CCharString&)=&CScriptBase::AddSpawnedFunction;
    check(bind && post && spawn);
    int cases=0;
    for(int wait=0;wait<64;++wait) for(int stop=0;stop<=wait+1;++stop) {
        stage=regions=objectives=launches=ticks=frames=0;
        witch=wait;cancelAt=stop;
        currentOwner=Trophy::Alloc(reinterpret_cast<CScriptDataBase*>(&quest),iface);
        check(currentOwner && reinterpret_cast<Quest*>(currentOwner)->game==&game && reinterpret_cast<Quest*>(currentOwner)->master==&quest);
        Trophy* instance=static_cast<Trophy*>(currentOwner);
        instance->Trophy::Init();instance->Trophy::RegisterMain();
        instance->Trophy::Main();
        int count=stop ? stop : wait+1;
        check(regions==count && ticks==count && frames==(stop && stop<=wait?stop:wait));
        check(stage==(stop?7:9) && objectives==!stop && launches==!stop);
        check(pending && !pending->StopRunning);
        gi[12]=(void*)&region;guild=wait%7;witch=wait%5;
        checks=marked=removed=frames=ticks=cancelAt=0;
        pending->SuspendableProcess();
        check(marked==1 && removed==1 && pending->StopRunning && frames==wait%7+wait%5);
        gi[12]=(void*)&trophyRegion;
        delete pending;pending=0;delete currentOwner;currentOwner=0;++cases;
    }
    printf("00ee6e90_TEST PASS %d factory, objective and spawned marker cases\n",cases);
}

static int one(bool isLive,int count,int nwait,int stop) {
    live=isLive;requested=count;waits=nwait;cancelAt=stop;
    conversions=ticks=heroCalls=setCalls=cameraOn=cameraOff=started=ended=frames=announced=spoken=deactivated=0;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    active->StopRunning=stop==1;
    reinterpret_cast<CScriptBase*>(&quest)->PActiveThread=active;
#endif
    expectedWait=0;reinterpret_cast<Script*>(&quest)->Script::Main();
    check(conversions==spoken && cameraOn==(started!=0));
    check(announced==spoken && started==ended && heroCalls==spoken+1 && cameraOn==started);
    if (!stop) {
        check(setCalls==int(isLive) && spoken==(isLive?count:0) && frames==spoken*nwait && deactivated==1 && cameraOn==cameraOff);
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    } else {
        check(!deactivated && active->StopRunning && setCalls==(stop>=2) && started==(stop>=3));
        check(!cameraOff && frames==(stop<=3 ? 0:stop-3));
        if (stop<=3) check(!spoken);
        else check(nwait && spoken==1+(stop-4)/nwait);
    }
    return !isLive ? 0 : !count ? 1 : 3+count*nwait;
#else
    } else {check(ticks==stop && !deactivated && frames<=spoken*nwait);}
    return ticks;
#endif
}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
// The stand-alone test has no constructor companions. Keep the virtual
// service bodies available without manufacturing either production vtable.
template<class T> struct ServiceTable : T {
    virtual ~ServiceTable() {}
};
template struct ServiceTable<CScriptThing>;
template struct ServiceTable<Handle>;
#endif
namespace {
struct ActorDouble: public CScriptThing {
    explicit ActorDouble(const CScriptThing& actor):CScriptThing(actor) {}
};
struct HandleDouble: public Handle {};
struct ObjectDouble: public CBaseObject {};
}
int main() {
    static void* gi[656];static void* vi[76];static void** implementation=vi;
    for (int i=0;i<656;++i) gi[i]=(void*)&unreachable;
    gi[70]=(void*)&getHero;gi[596]=(void*)&fillSet;gi[371]=(void*)&fixCamera;gi[8]=(void*)&startEntity;gi[113]=(void*)&title;gi[7]=(void*)&frame;
    gi[655]=(void*)&questName;gi[281]=(void*)&endQuest;vi[75]=(void*)&isAlive;
    game.methods=gi;quest.game=&game;hero.implementation=&implementation;hero.info=0;
    check(sizeof(Quest)==sizeof(NScript::CV_TrophyDealerScript));
    check(!reinterpret_cast<Script*>(&quest)->IsActiveThreadTerminating());
    {
        ObjectDouble base;
#ifdef FABLE_TEST_WITH_SCRIPT_PORTS
        HandleDouble handle;
        ActorDouble actor(*reinterpret_cast<const CScriptThing*>(&hero));
#endif
        GFIntToCharString(ids[0]);
    }

    { CScriptBase host; }
    reinterpret_cast<Script*>(&quest)->Script::Init();
    reinterpret_cast<Script*>(&quest)->Script::RegisterMain();
#ifdef FABLE_TEST_WITH_MARKER
    exerciseMarker(gi);
    exerciseTrophy(gi);
#endif
    int cases=0;int counts[]={0,1,3};
    for(int l=0;l<=1;++l) for(int k=0;k<3;++k) for(int w=0;w<=15;++w) {
        int maximum=one(l!=0, counts[k], w, 0);++cases;
        for(int stop=1;stop<=maximum;++stop) {one(l!=0,counts[k],w,stop);++cases;}
    }
    printf("00ee91e0_TEST PASS %d speech, cancellation and cleanup paths\n",cases);
    return 0;
}
