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
#include "engine/CV_AmbushScamScript.h"
#include "engine/CEntityScriptBinding.h"
#include "engine/CSpawnedFunc.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_def_global.h"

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

typedef NScript::CV_AmbushScamScript Quest;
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

Text dictionary[]={{"AS_Ambusher",11},
    {"AS_Buddy",8},
    {"AS_Trickster",12},
    {"FromWitchwood1",14},
    {"NORTH",5},
    {"Name",4},
    {"Quest",5},
    {"REGION_ENTRANCE_POINT",21},
    {"V_AmbushScamEvil",16},
    {"V_AmbushScamGood",16},
    {"WatchForQuestFinished",21},
    {"WatchForRegionTransition",24},
    {"Witchwood2",10},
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
    for(int i=0;i<14;++i)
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
template<> inline CCountedPointer<CActiveEntityScriptBase> Binding::CreateActiveEntityScript(const CScriptThing&, FableNScriptUInt64){abort();}
#define ENTITY_ALLOC(name) inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Quest::name::Alloc(Quest&,CScriptDataBase*,const CScriptThing&){abort();}
ENTITY_ALLOC(CAS_Ambusher)
ENTITY_ALLOC(CAS_Trickster)
ENTITY_ALLOC(CAS_Buddy)
#undef ENTITY_ALLOC
inline void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* ptr) {
    static const char* names[]={"AS_Ambusher","AS_Trickster","AS_Buddy"};
    Binding::TAllocFunc callbacks[]={&Quest::CAS_Ambusher::Alloc,&Quest::CAS_Trickster::Alloc,&Quest::CAS_Buddy::Alloc};
    Binding* b=static_cast<Binding*>(ptr);
    assert(this==quest && bindings<3 && !localPosts);
    assert(b->PParentScript==quest && b->Flags==1 && b->ClassAllocValid);
    assert(!strcmp(text(b->GetEntityScriptName()),names[bindings]) && b->ClassAllocFunc==callbacks[bindings]);
    ++bindings;
    delete b;
}
inline void CScriptBase::PostAddScriptedEntities() {
    assert(this==quest && bindings==3 && !localPosts); ++localPosts;
}
inline void Quest::WatchForQuestFinished() { abort(); }
inline void Quest::WatchForRegionTransition() { abort(); }
inline void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* ptr,const CCharString& name) {
    Spawn* task=static_cast<Spawn*>(ptr);
    assert(this==quest && posts==1 && !task->ID && !*text(name) && task->PClass==quest);
    if(spawned==0) { assert(task->Func==&Quest::WatchForQuestFinished && !strcmp(text(task->Name),"WatchForQuestFinished")); }
    else if(spawned==1) { assert(task->Func==&Quest::WatchForRegionTransition && !strcmp(text(task->Name),"WatchForRegionTransition")); }
    else abort();
    ++spawned;
    delete task;
}

CDefPointer<const CScriptDef> pGlobalScriptDef;
inline const CCharString& CCharString::operator=(const CCharString& other) {
    PStringData=other.PStringData;
    return *this;
}
namespace {
int category,activation,ending,enabled,deactivations,approach,spring,wrong,entrances;
void FABLE_FASTCALL advance(Interface*,void*) {
    assert(++frames<20);
    if (spawned) quest->QuestFinished=true;
}
bool FABLE_FASTCALL region(Interface*,void*,CCharString& out) {
    if(frames<delay) return false;
    out=CCharString(wrong==1 && frames==delay ? "Wrong" : "Witchwood2");
    return true;
}
CScriptThing* FABLE_FASTCALL nearest(Interface*,void*,CScriptThing* out,const CScriptThing& h,const CCharString& name) {
    assert(&h==hero && !strcmp(text(name),"REGION_ENTRANCE_POINT"));
    new(out) CScriptThing;
    attach(*out,actors[0]);
    ++entrances;
    return out;
}
CCharString* FABLE_FASTCALL entrance(Actor* a,void*,CCharString* out) {
    assert(a==actors);
    return new(out) CCharString(wrong==2 && frames==delay ? "Wrong" : "FromWitchwood1");
}
int FABLE_FASTCALL moral(Interface*,void*) { return category; }
void FABLE_FASTCALL activate(Interface*,void*,const CCharString& name) {
    assert(!activation && !quest->QuestActivated);
    assert(!strcmp(text(name),category>=3 ? "V_AmbushScamGood":"V_AmbushScamEvil"));
    ++activation;
}
void FABLE_FASTCALL deactivate(Interface*,void*,const CCharString& name,unsigned long arg) {
    assert(!arg && enabled==2 && deactivations<2);
    assert(!strcmp(text(name),deactivations ? "Quest" : quest->MoralitySwitch ? "V_AmbushScamGood":"V_AmbushScamEvil"));
    ++deactivations;
}
void FABLE_FASTCALL generators(Interface*,void*,const CCharString& name,bool state) {
    assert(posts && !strcmp(text(name),"Witchwood2") && enabled==(int)state);
    ++enabled;
}
}
inline void Quest::TricksterApproach(){ assert(this==quest && !approach && spawned==2); ++approach; }
inline void Quest::SpringAmbush(){ assert(this==quest && !spring && TricksterApproachComplete); ++spring; }
inline void Quest::AssignMoralityEtcForEvilEnding(){ assert(this==quest && !ending); ending=1; }
inline void Quest::AssignMoralityEtcForGoodEnding(){ assert(this==quest && !ending); ending=2; }

int main() {
    requireActive(&CScriptBase::IsActiveThreadTerminating);
    requireActive(&CScriptBase::AddEntityScriptBinding);
    requireActive(&CScriptBase::PostAddScriptedEntities);
    requireActive(&CScriptBase::AddSpawnedFunction);
    {
        Binding b("",quest,&Quest::CAS_Ambusher::Alloc,0);
        Spawn task("",0,quest,&Quest::WatchForQuestFinished);
        CCharString empty,s("Quest"),copy(s);
        CScriptThing x,y; x=y;
    }
    interfaceTable[64]=(void*)post;
    interfaceTable[70]=(void*)player;
    interfaceTable[655]=(void*)current;
    requireActive(&Quest::TricksterApproach);
    requireActive(&Quest::SpringAmbush);
    requireActive(&Quest::AssignMoralityEtcForEvilEnding);
    requireActive(&Quest::AssignMoralityEtcForGoodEnding);
    interfaceTable[7]=(void*)advance;
    interfaceTable[22]=(void*)region;
    interfaceTable[81]=(void*)nearest;
    interfaceTable[158]=(void*)moral;
    interfaceTable[276]=(void*)activate;
    interfaceTable[281]=(void*)deactivate;
    interfaceTable[558]=(void*)generators;
    actorTable[3]=(void*)entrance;
    union { double align; unsigned char bytes[sizeof(CScriptDef)]; } info;
    CScriptDef* def=reinterpret_cast<CScriptDef*>(info.bytes);
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=def;
    CScriptThing h;
    hero=&h;
    const int baseline=strings;
    int completed=0;
    for(int i=0;i<4096;++i) {
        memset(&script,0,sizeof(script));
        *reinterpret_cast<void**>(script.bytes+0x40)=&game;
        steps=bindings=localPosts=posts=spawned=frames=0;
        activation=ending=enabled=deactivations=approach=spring=entrances=0;
        bool active=quest->QuestActivated=(i&1)!=0;
        bool finished=quest->QuestFinished=(i&2)!=0;
        quest->MoralitySwitch=(i&4)!=0;
        bool started=quest->TricksterApproachComplete=(i&8)!=0;
        bool sprung=quest->AmbushSpringComplete=(i&16)!=0;
        quest->HeroAttackOnTricksterAfterAmbush=(i&32)!=0;
        quest->HeroAttackOnTricksterKillingBlow=(i&64)!=0;
        quest->TricksterKilledAfterBeingSpared=(i&128)!=0;
        quest->HeroTalkToTrickster=(i&256)!=0;
        delay=(i/13)%4;
        wrong=(i/11)%3;
        category=(i/7)%6;
        stop=(i&512) ? 1+i%25 : 100;
        def->AmbushScamTricksterApproachProximityLow=0.5f+i;
        quest->Quest::Main();
        assert(strings==baseline && actors[0].refs.RefCount==1);
        assert(posts==1 && enabled>=1);
        if(steps==stop) { assert(!deactivations); continue; }
        ++completed;
        assert(enabled==2 && deactivations==2 && spawned==2);
        assert(activation==!active && quest->QuestActivated);
        assert(entrances==(active ? int(wrong==1) : 1+int(wrong!=0)));
        assert(quest->TricksterApproachProximity==0.5f+i);
        assert(quest->MoralitySwitch==(active ? (i&4)!=0 : category>=3));
        assert(approach==(!finished && !started) && spring==(!finished && !sprung));
        assert(ending==((!finished || sprung) ? (i&224) ? 1 : (i&256) ? 2 : 0 : 0));
    }
    assert(completed>=2048 && completed<4096);
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=0;
    printf("00e2b090_TEST PASS 4096 AmbushScam Main cases (%d complete)\n",completed);
}
