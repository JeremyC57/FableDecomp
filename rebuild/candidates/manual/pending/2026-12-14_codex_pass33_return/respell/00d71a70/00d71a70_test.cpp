#define FABLE_TEST_WITH_STRING_OWNERS
#define FABLE_TEST_WITH_SCRIPT_PORTS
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
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_PASS32
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "fable_string.h"
#include "engine/CScriptThing.h"
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HangingTreeGoodScript.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/TRet.h"

#ifndef FABLE_TEST_WITH_STRING_OWNERS
CCharString CScriptThing::GetDataString() const {
    if (PImp.IsNull()) return NullString;
    return PImp->GetDataString();
}
#endif
// Unused script slots are supplied only in the isolated test.
#ifndef FABLE_TEST_WITH_SCRIPT_SLOTS
void CScriptThing::DecrementScriptCounter() { abort(); }
bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
float CScriptThing::GetAngleXY() const { abort(); }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
CCharString CScriptThing::GetCurrentMapName() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_STRING_OWNERS
CCharString CScriptThing::GetDefName() const { return PImp.Data ? PImp.Data->GetDefName() : NullString; }
#endif
C3DVector CScriptThing::GetFocalPos() const { abort(); }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
CCharString CScriptThing::GetHomeMapName() const { abort(); }
#endif
C3DVector CScriptThing::GetHomePos() const { abort(); }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
const CCharString& CScriptThing::GetName() const { return PImp.Data ? PImp.Data->GetName() : NullString; }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
CThing* CScriptThing::GetPThing() const { abort(); }
#endif
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
long CScriptThing::GetScriptCounter() { abort(); }
void CScriptThing::IncrementScriptCounter() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsAwareOfHero() const { abort(); }
#endif
bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsDead() const { abort(); }
#endif
bool CScriptThing::IsNull() const { return !PImp.Data || PImp.Data->IsNull(); }
bool CScriptThing::IsOpenDoor() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsSneaking() const { abort(); }
#endif
bool CScriptThing::IsSummonedCreature() const { abort(); }
bool CScriptThing::IsUnconscious() const { abort(); }
bool CScriptThing::IsUsable() const { abort(); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
#endif
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgIsKicked() const { abort(); }
#endif
bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
bool CScriptThing::MsgOpenedChest() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
#endif
bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedFlourish() const { abort(); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
#endif
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
void CScriptThing::SetAsUsable(bool) { abort(); }
#endif
void CScriptThing::SetDataString(const CCharString&) { abort(); }
void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
#endif
void CScriptThing::UpdateThingAttachment() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }
#endif
bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }

#endif

#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif


typedef NScript::CQ_HangingTreeGoodScript Quest;
typedef Quest::CHTG_Prisoner Prisoner;
typedef CScriptGameResourceObjectScriptedThingBase Handle;

C3DVector CScriptThing::NullCoord;
void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { abort(); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, const char*, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing&, const CCharString&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString&, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString&, long, bool, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing&, EScriptEntityMoveType, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() { abort(); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Wait(float) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Validate() const { abort(); }
namespace {
union Image { double alignment; unsigned char bytes[sizeof(Quest)]; } script;
void* interfaceTable[920];
void* actorTable[920];
struct Interface { void** table; } game={interfaceTable};
struct Actor {
    void** table; int state; CCPPointerInfo* refs;
} actors[3];
struct Text { const char* value; unsigned long length, capacity, padding[2]; };


CEntityScriptBase* entity;
Quest* owner=reinterpret_cast<Quest*>(script.bytes);
Text dictionary[]={{"REGION_EXIT_POINT",17},{"NoQuestRoute",12},{"PATH",4},
    {"TEXT_QST_030_GUARD_PRISONER_ESCAPING",36},{"TEXT_QST_030_PRISONER_RETURNING",31},
    {"TEXT_QST_030_FAILURE_PRISONER_ESCAPED",37},
    {"HUD_ORB_QUEST_CORE",18},{"SCRIPT_NAME_HERO",16},{"HTG_Executioner",15}};
int marked,killer;
int strings,objects,checks,stop,predicates,frames,tries,delay,bound,pushes,stage,scenario;
int follows,clears,moves,fades,pauses,warnings,returns,drops,requests;
bool valid;
C3DVector exitPos;
CScriptThing* hero;
CScriptThing* me;
const CCharString* route;
bool equal(const CCharString& text,int id) {
    const void* data=0; memcpy(&data,&text,sizeof(data)); return data==&dictionary[id];
}
void attach(CScriptThing& handle,Actor& actor) {
    actor.table=actorTable;
    handle.PImp.Data=reinterpret_cast<CScriptThing*>(&actor);
    handle.PImp.Info=actor.refs;
    ++actor.refs->RefCount;
}

void FABLE_FASTCALL advance(Interface* self,void*) {
    assert(self==&game && ++frames<80);
    if(!bound) return;
    if(!owner->PartySuccessfullySetUp) { owner->PartySuccessfullySetUp=true; return; }
    if(++stage>=5) owner->HTG_State=7;
}
bool FABLE_FASTCALL start(Interface*,void*,const CScriptThing& who,Handle&,int priority) {
    assert(&who==me && priority==4);
    valid=tries++>=delay;
    return valid;
}
void FABLE_FASTCALL hands(Interface*,void*,CScriptThing& who,bool flag) {
    assert(&who==me && flag && valid); ++bound;
}
void FABLE_FASTCALL push(Interface*,void*,const CScriptThing& who,bool flag) {
    assert(&who==me && !flag && bound); ++pushes;
}
CScriptThing& FABLE_FASTCALL getHero(Interface*,void*) { return *hero; }
CScriptThing* FABLE_FASTCALL exitPoint(Interface*,void*,CScriptThing* out,const CScriptThing& who,const CCharString& name) {
    assert(&who==me && equal(name,0));
    ++requests; new(out) CScriptThing;
    attach(*out,actors[0]); return out;
}
bool FABLE_FASTCALL living(Actor* self,void*) {
    return self==actors+1 || scenario!=3;
}
const CCharString& FABLE_FASTCALL getName(Actor*,void*) { return *route; }
const C3DVector& FABLE_FASTCALL position(Actor*,void*) { return exitPos; }
long FABLE_FASTCALL beginLine(Interface*,void*,const CScriptThing& who,bool a,bool b) {
    assert(!a && !b && (&who==me || &who==&owner->Leader)); return 80;
}
void FABLE_FASTCALL add(Interface*,void*,long id,const CScriptThing& person) {
    assert(id==80 && &person==hero);
}
void FABLE_FASTCALL line(Interface*,void*,long id,const CCharString& text,bool flag,const CScriptThing& speaker,const CScriptThing& to) {
    assert(!flag && id==80 && &to==hero);
    if (equal(text,3)) {assert(&speaker==&owner->Leader); ++warnings;}
    else {assert(equal(text,4) && &speaker==me); ++returns;}
}
void FABLE_FASTCALL mark(Interface* self,void*,const CScriptThing& who,const CCharString& text) {
    assert(self==&game && &who==me && equal(text,6));
    ++marked;
}
bool FABLE_FASTCALL killed(Actor* self,void*,const CCharString& text) {
    assert(self==actors+1);
    if(equal(text,7)) return killer==0;
    if(equal(text,8)) return killer==1;
    return killer==2;
}
void FABLE_FASTCALL pauseFor(Interface*,void*,float amount) {
    assert(amount==10 && owner->BanditsFlee); ++pauses;
}
}
CCharString::CCharString():PStringData(0) { ++strings; }
CCharString::CCharString(const CCharString& other):PStringData(other.PStringData) { ++strings; }
CCharString::CCharString(const char* text,long length):PStringData(0) {
    assert(length==-1);
    if (!*text) { ++strings; return; }
    for(int i=0;i<9;++i)
        if(!strcmp(text,dictionary[i].value)) PStringData=reinterpret_cast<CCharStringData*>(&dictionary[i]);
    assert(PStringData);
    ++strings;
}
CCharString::~CCharString() { assert(strings>0); --strings; }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
CCharString CScriptThing::NullString;
#endif


CBaseObject::CBaseObject():IntelligentPointer(0) { ++objects; }
CBaseObject::~CBaseObject() { assert(objects>0); --objects; }
void CBaseObject::Validate() const { abort(); }
bool NScript::CIsThingAlive::operator()() const { return Thing.IsAlive(); }
NScript::CPredicateBase* NScript::CIsThingAlive::Clone() const { return 0; }
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& predicate) {
    typedef NScript::CIsThingAlive Check;
    const Check& p=static_cast<const Check&>(predicate);
    assert(p.Check::operator()() && !p.Check::Clone() && !frames);
    ++predicates;
}
bool CEntityScriptBase::IsActiveThreadTerminating() const {
    assert((void*)this==entity && checks<64); return ++checks>=stop;
}
bool CCharString::operator!=(const char* value) const {
    assert(!strcmp(value,"NoQuestRoute")); return !equal(*this,1);
}
const CCharString& CCharString::operator=(const char* value) {
    assert(!strcmp(value,dictionary[5].value)); PStringData=reinterpret_cast<CCharStringData*>(&dictionary[5]); return *this;
}
bool Handle::IsValid() const { return valid; }
void Handle::Release() { assert(valid); ++drops; valid=false; }
void Handle::FollowThing(const CScriptThing& who,float dist,bool flag) {
    assert(&who==&owner->Leader && dist==1 && flag); ++follows;
}
void Handle::ClearCommands() { ++clears; }
void Handle::MoveToPosition(const C3DVector& p,float distance,EScriptEntityMoveType method,bool a,bool b) {
    assert(&p==&exitPos && !distance && !method && !a && b); ++moves;
}
bool Handle::IsPerformingScriptTask() const {return scenario!=5;}
void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool) {abort();}
void Handle::AskHeroQuestion(const CScriptThing&,const char*,const CCharString&,const CCharString&,const CCharString&,bool,bool) { abort(); }
void Handle::PlayAnimation(const CCharString&,bool,bool,bool,bool,bool,bool,bool) {abort();}
bool FABLE_FASTCALL IsDistanceBetweenThingsOver(const CScriptThing& one,const CScriptThing& two,float d) {
    assert(&one==me);
    if(d==12) {assert(&two==&owner->Leader); return scenario==7 && stage==2;}
    assert(&two==hero && d==4); return stage>=4;
}
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& one,const CScriptThing& two,float d) {
    assert(&one==me);
    if(d==1.5f) {assert((void*)two.PImp.Data==actors); return scenario==6 && stage==2;}
    assert(&two==hero && d==3); return scenario==7 && stage==3;
}
void FABLE_FASTCALL FadeOutAndKillEntity(const CScriptThing& who,float delay,bool a,bool b) {
    assert(&who==me && delay==0.5f && a && b); ++fades;
}
void CEntityScriptBase::Init() {}
void CEntityScriptBase::OnPersist(CPersistContext&) {}
void CEntityScriptBase::OnPredicateFail() {}
void CEntityScriptBase::OnInterrupted() {}
template<> CCountedPointer<CEntityScriptBase>::~CCountedPointer();
template<class T> static void require(T p) { assert(p!=0); }
int main() {
    interfaceTable[7]=(void*)advance; interfaceTable[8]=(void*)start;
    interfaceTable[70]=(void*)getHero; interfaceTable[81]=(void*)exitPoint;
    interfaceTable[364]=(void*)beginLine; interfaceTable[365]=(void*)add;
    interfaceTable[366]=(void*)line; interfaceTable[376]=(void*)pauseFor;
    interfaceTable[494]=(void*)hands; interfaceTable[745]=(void*)push;
    actorTable[1]=(void*)getName; actorTable[6]=(void*)position; actorTable[75]=(void*)living;
    require(&CEntityScriptBase::SetPredicate); require(&CEntityScriptBase::IsActiveThreadTerminating);
    require(&IsDistanceBetweenThingsUnder); require(&IsDistanceBetweenThingsOver); require(&FadeOutAndKillEntity);
    require(&Handle::IsValid); require(&Handle::Release);
    interfaceTable[350]=(void*)mark; actorTable[18]=(void*)killed;
    { CCharString s("PATH"),copy(s); assert(copy!="NoQuestRoute"); copy=dictionary[5].value; }
    { CScriptThing x; CScriptThing copy(x); x=copy; }
    // Keep two counted handles alive so each actor has a real reference block.
    *reinterpret_cast<void**>(script.bytes+0x40)=&game;
    CScriptThing empty;
    CCountedPointer<CEntityScriptBase> target=Prisoner::Alloc(*owner,0,empty);
    CCountedPointer<CEntityScriptBase> prisoner=Prisoner::Alloc(*owner,0,empty);
    memcpy(&actors[0].refs,reinterpret_cast<const char*>(&target)+4,4);
    memcpy(&actors[1].refs,reinterpret_cast<const char*>(&prisoner)+4,4);
    assert(actors[0].refs->RefCount==1 && actors[1].refs->RefCount==1);
    int baseline=strings,full=0;
    for(int i=0;i<4096;++i) {
        memset(&script,0,sizeof(script)); *reinterpret_cast<void**>(script.bytes+0x40)=&game;
        scenario=i%8; delay=i/8%4; stop=i/32%32+1;
        owner->HTG_State=scenario==0 ? 7 : scenario==1 ? 2 : scenario==2 ? 1 : 5;
        owner->PartySuccessfullySetUp=(i&1024)!=0;
        valid=false;
        checks=frames=predicates=tries=bound=pushes=stage=0;
        follows=clears=moves=fades=pauses=warnings=returns=drops=requests=0;
        {
            CScriptThing character;
            hero=&character;
            CScriptThing source;
            attach(source,actors[1]);
            CCountedPointer<CEntityScriptBase> ptr=Prisoner::Alloc(*owner,0,source);
            entity=ptr.Get();
            assert(entity && ptr.GetReferenceCount()==1 && entity->GetParentScript()==owner);
            unsigned char* bytes=reinterpret_cast<unsigned char*>(entity);
            assert(!*reinterpret_cast<void**>(bytes+24));
            assert(!*reinterpret_cast<void**>(bytes+32) && !*reinterpret_cast<void**>(bytes+36));
            me=reinterpret_cast<CScriptThing*>(bytes+8);
            bytes[40]=0;
            bytes[41]=1;
            marked=0;
            entity->Init();
            assert(marked==1 && bytes[41]==0);
            CCharString name(scenario==4 ? "NoQuestRoute" : "PATH");
            route=&name;
            entity->Main();
            bool originalFailure=owner->MissionFailed;
            owner->MissionFailed=owner->MissionSucceeded=owner->HeroKilledPrisoner=false;
            killer=i%4;
            entity->OnPredicateFail();
            assert(owner->MissionSucceeded==(killer<2));
            assert(owner->HeroKilledPrisoner==(killer==0));
            assert(owner->MissionFailed==(killer==2));
            owner->MissionFailed=originalFailure;
        }
        assert(predicates==1 && checks==stop && bound==pushes && bound==int(stop>delay+2));
        assert(tries==(stop<=delay+1 ? stop-1 : delay+1));
        assert(moves==0 || scenario==5);
        assert(fades==pauses && owner->MissionFailed==(fades!=0) && owner->BanditsFlee==(fades!=0));
        if(fades) assert(equal(owner->ReasonForFailing,5));
        if(stop==32) {
            ++full;
            assert(drops==1 && !valid && clears && owner->HTG_State==7);
            assert(follows==int(scenario==1 || scenario==7));
            assert(warnings==int(scenario==7) && returns==warnings);
            assert(moves==(scenario==5 ? 4 : 0));
            assert(fades==int(scenario==6));
            assert(requests==(scenario==3 || scenario==4 ? 4 : scenario>=5 ? 1 : 0));
        }
        assert(objects==0 && strings==baseline && actors[0].refs->RefCount==1 && actors[1].refs->RefCount==1);
    }
    printf("00d71a70_TEST PASS (4096 cases, %d full paths)\n",full);
    return 0;
}
