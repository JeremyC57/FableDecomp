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
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HangingTreeGoodScript.h"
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

inline const C3DVector& CScriptThing::GetPos() const { return PImp.Data ? PImp.Data->GetPos() : NullCoord; }
#endif

#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif


typedef NScript::CQ_HangingTreeGoodScript Quest;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef std::vector<CScriptThing> Things;
C3DVector CScriptThing::NullCoord;
inline void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { abort(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
inline CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, const char*, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing&, const CCharString&) { abort(); }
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
namespace {
union Image { double alignment; unsigned char bytes[sizeof(Quest)]; } script;
void* interfaceTable[920];
void* actorTable[920];
struct Interface { void** table; } game={interfaceTable};
struct Actor {
    void** table; int state; CCPPointerInfo refs;
    Actor():table(0),state(0),refs(1,0,0) { refs.Data=this; }
} actors[12];
struct Text { const char* value; unsigned long length, capacity, padding[2]; };


Text dictionary[]={{"HTG_FinalAmbushPoint",20},
    {"HTG_Boss",8},
    {"HTG_ExecutionerStandPoint",25},
    {"HTG_ChoppingBlock",17},
    {"HTG_Executioner",15},
    {"CREATURE_EXECUTIONER",20},
    {"HUD_ORB_QUEST_CORE",18},
    {"FACTION_VILLAGER",16},
    {"OPINION_SOURCE_INANIMATE_EVIL_HIGH",34},
    {"OPINION_SOURCE_INANIMATE_GOOD_HIGH",34},
    {"FinalHTG_FreedomFighter",23},
    {"TEXT_QST_030_FAILURE_EXECUTIONER_KILLED",39},
    {"TEXT_QUEST_HANGING_TREE_GOOD_OBJECTIVE_02",41},
    {"BowerstoneSlums",15},
    {"Quest",5},
    {"Class",5}};

Quest* owner=reinterpret_cast<Quest*>(script.bytes);
int objects,strings,checks,stop,lookups,starts,created,markers,allies,factions,opinions;
int follows,clears,moves,spawns,targets,frames,approach,rounds,attempts,drops,power,delay;
int outcome,limit;
bool missing,collected;
C3DVector locations[5];
CScriptThing* hero;
Handle* handles[3];
bool equal(const CCharString& text,int id) {
    const void* data=0; memcpy(&data,&text,sizeof(data)); return data==&dictionary[id];
}
void attach(CScriptThing& handle,Actor& actor) {
    actor.table=actorTable;
    handle.PImp.Data=reinterpret_cast<CScriptThing*>(&actor);
    handle.PImp.Info=&actor.refs;
    ++actor.refs.RefCount;
}

int id(const CScriptThing& thing) {
    for(int i=0;i<12;++i) if ((void*)thing.PImp.Data==actors+i) return i;
    abort(); return -1;
}
CScriptThing* make(CScriptThing* out,int who) {
    new(out) CScriptThing; attach(*out,actors[who]); return out;
}
CScriptThing* FABLE_FASTCALL lookup(Interface*,void*,CScriptThing* out,const CCharString& key) {
    assert(lookups<5 && equal(key,lookups)); return make(out,lookups++);
}
bool FABLE_FASTCALL living(Actor* self,void*) {
    if(self==actors+4) return (!missing || created) && !(collected && outcome==1 && rounds>0);
    if(self==actors+1) return rounds<limit;
    assert(self==actors+7);
    return false;
}
const C3DVector& FABLE_FASTCALL point(Actor* self,void*) {
    assert(self==actors || self==actors+2 || self==actors+3);
    return locations[self-actors];
}
CCharString* FABLE_FASTCALL data(Actor* self,void*,CCharString* out) {
    assert(self==actors); return new(out) CCharString("Class");
}
void FABLE_FASTCALL frame(Interface*,void*) {
    if(collected) ++rounds;
    assert(++frames<20);
}
CCharString* FABLE_FASTCALL quest(Interface*,void*,CCharString* out) {
    return new(out) CCharString("Quest");
}
void FABLE_FASTCALL objective(Interface*,void*,const CCharString& name,const CCharString& title,
                             const CCharString&,const CCharString& region) {
    assert(equal(name,14) && equal(title,12) && equal(region,13));
}
CScriptThing& FABLE_FASTCALL player(Interface*,void*) { return *hero; }
CScriptThing* FABLE_FASTCALL create(Interface*,void*,CScriptThing* out,const CCharString& key,
                                  const C3DVector& at,const CCharString& tag,bool flag) {
    assert(missing && !flag && equal(key,5) && &at==locations+2 && equal(tag,4));
    ++created; return make(out,4);
}
CScriptThing* FABLE_FASTCALL spawn(Interface*,void*,CScriptThing* out,const CCharString& name,
                                 const C3DVector& at,float r,const CCharString& tag,bool flag) {
    assert(!flag && r==1 && &at==locations && equal(tag,10) && equal(name,15) && spawns<4);
    return make(out,8+spawns++);
}
void FABLE_FASTCALL mark(Interface*,void*,const CScriptThing& actor,const CCharString& key) {
    assert(id(actor)==4 && equal(key,6)); ++markers;
}
void FABLE_FASTCALL faction(Interface*,void*,const CScriptThing& actor,const CCharString& key) {
    assert(id(actor)==4 && equal(key,7)); ++factions;
}
void FABLE_FASTCALL opinion(Interface*,void*,const CScriptThing& actor,const CCharString& key) {
    assert(equal(key,id(actor)==5 ? 9 : 8)); ++opinions;
}
void FABLE_FASTCALL ally(Interface*,void*,const CScriptThing& a,const CScriptThing& b) {
    assert(id(a)==4 || id(b)==4); ++allies;
}
bool FABLE_FASTCALL start(Interface*,void*,const CScriptThing& who,Handle& h,int priority) {
    assert(starts<4 && priority==(starts==2 ? 3 : 4));
    assert(id(who)==(starts==1 ? 6 : starts==2 ? 1 : 4));
    if(starts<3) handles[starts]=&h; else assert(handles[0]==&h);
    ++starts; return true;
}
void FABLE_FASTCALL target(Interface*,void*,const CScriptThing& source,const CScriptThing& dest) {
    if(collected) assert((id(source)==1 && id(dest)==4) || (id(source)==4 && id(dest)==7));
    else assert(id(source)==7+spawns && (id(dest)==4 || id(dest)==5));
    ++targets;
}
long FABLE_FASTCALL group(Interface*,void*,const CCharString& tag,Things& fighters) {
    assert(spawns==4 && !fighters.size() && equal(tag,10)); collected=true; return 0;
}
CScriptThing* FABLE_FASTCALL nearest(Interface*,void*,CScriptThing* out,const CScriptThing& who,const CCharString& tag) {
    assert(id(who)==4 && equal(tag,10)); return make(out,7);
}
void FABLE_FASTCALL combat(Interface*,void*,const CScriptThing& who,float amount) {
    assert(id(who)==4 && amount==(power ? 100.0f : 20.0f)); ++power;
}
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CCharString::CCharString():PStringData(0) { ++strings; }
inline CCharString::CCharString(const CCharString& other):PStringData(other.PStringData) { ++strings; }
inline CCharString::CCharString(const char* text,long length):PStringData(0) {
    assert(length==-1);
    if (!*text) { ++strings; return; }
    for(int i=0;i<16;++i)
        if(!strcmp(text,dictionary[i].value)) PStringData=reinterpret_cast<CCharStringData*>(&dictionary[i]);
    assert(PStringData);
    ++strings;
}
inline CCharString::~CCharString() { assert(strings>0); --strings; }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
CCharString CScriptThing::NullString;
#endif


inline CBaseObject::CBaseObject():IntelligentPointer(0) { ++objects; }
inline CBaseObject::~CBaseObject() { assert(objects>0); --objects; }
inline void CBaseObject::Validate() const { abort(); }

inline bool CScriptBase::IsActiveThreadTerminating() {
    assert(this==owner && checks<64); return ++checks>=stop;
}
inline const CCharString& CCharString::operator=(const char* text) {
    assert(!strcmp(text,dictionary[11].value));
    PStringData=reinterpret_cast<CCharStringData*>(&dictionary[11]); return *this;
}
inline bool Handle::IsValid() const { return starts>0 && this==handles[0]; }
inline void Handle::Release() { assert(power==1 && this==handles[0]); ++drops; }
inline void Handle::FollowThing(const CScriptThing& who,float d,bool b) {
    int expected[]={6,4,4};
    assert(follows<3 && this==handles[follows] && id(who)==expected[follows] && d==1 && b); ++follows;
}
inline void Handle::ClearCommands() { ++clears; }
inline void Handle::MoveToPosition(const C3DVector& p,float d,EScriptEntityMoveType m,bool a,bool b) {
    assert(&p==locations+(this==handles[0] ? 2 : 3) && (d==0 || d==1) && !m && !a && b); ++moves;
}
inline bool Handle::IsPerformingScriptTask() const { return outcome==0; }
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool) {abort();}
inline void Handle::AskHeroQuestion(const CScriptThing&,const char*,const CCharString&,const CCharString&,const CCharString&,bool,bool) {abort();}
inline void Handle::PlayAnimation(const CCharString&,bool,bool,bool,bool,bool,bool,bool) {abort();}
inline bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& one,const CScriptThing& two,float d) {
    assert(id(one)==4);
    if (d==5) {assert(id(two)==6); return approach++>=delay;}
    assert(id(two)==2 && d==1); return outcome==3;
}
inline bool FABLE_FASTCALL AreAllThingsInVectorDead(const Things& group) {
    assert(collected && group.size()==0);
    return true;
}
template<class T> static void require(T f) { assert(f!=0); }
int main() {
    interfaceTable[7]=(void*)frame; interfaceTable[8]=(void*)start;
    interfaceTable[70]=(void*)player; interfaceTable[72]=(void*)lookup;
    interfaceTable[75]=(void*)group; interfaceTable[77]=(void*)nearest;
    interfaceTable[91]=(void*)create; interfaceTable[92]=(void*)spawn;
    interfaceTable[296]=(void*)objective; interfaceTable[350]=(void*)mark;
    interfaceTable[451]=(void*)target; interfaceTable[466]=(void*)combat;
    interfaceTable[599]=(void*)ally; interfaceTable[601]=(void*)faction;
    interfaceTable[622]=(void*)opinion; interfaceTable[655]=(void*)quest;
    actorTable[3]=(void*)data; actorTable[6]=(void*)point; actorTable[75]=(void*)living;
    require(&CScriptBase::IsActiveThreadTerminating); require(&Handle::IsValid);
    require(&Handle::Release); require(&IsDistanceBetweenThingsUnder);
    require(&AreAllThingsInVectorDead);
    { Handle h; assert(!h.IsValid()); CCharString key("Class"),copy(key); copy=dictionary[11].value; }
    int baseline=strings,full=0;
    for(int n=0;n<4096;++n) {
        memset(&script,0,sizeof(script));
        *reinterpret_cast<void**>(script.bytes+0x40)=&game;
        checks=lookups=starts=created=markers=allies=factions=opinions=0;
        follows=clears=moves=spawns=targets=frames=approach=rounds=drops=power=0;
        collected=false;
        missing=n%2!=0; outcome=n/2%4; delay=n/8%4; limit=n/32%3+1; stop=n/96%32+1;
        owner->ExecutionerBeenAttacked=outcome==2 || outcome==3;
        owner->ExecutionerBeenAttackedByHero=outcome==3;
        int guards=n/1024%3;
        {
            CScriptThing character,guard[2];
            attach(character,actors[5]); hero=&character;
            for(int j=0;j<guards;++j) attach(guard[j],actors[7]);
            CScriptThing** v=reinterpret_cast<CScriptThing**>(&owner->CurrentGuardVector);
            v[0]=guard; v[1]=guard+guards; v[2]=guard+2;
            new(&owner->Prisoner) CScriptThing; attach(owner->Prisoner,actors[6]);
            owner->FinalRound();
            owner->Prisoner.~CScriptThing();
        }
        assert(lookups==5 && created==int(missing && stop>1));
        assert(markers==factions && objects==0 && strings==baseline);
        assert(!owner->MissionFailed || (outcome==1 && equal(owner->ReasonForFailing,11)));
        assert(spawns<=4 && (!collected || spawns==4));
        if(stop==32) {
            ++full;
            assert(collected && owner->MissionFailed==(outcome==1));
            assert(allies==2+2*guards && markers==1 && opinions==7);
            assert(starts==3+int(outcome==2) && follows==3);
            assert(drops==int(outcome==2) && power==2*drops);
            assert(targets==5+int(outcome==2));
            assert(rounds==(outcome==1 ? 1 : limit));
            assert(moves==1+(outcome==3 ? 2*limit : outcome==2 ? limit : 0));
        }
        for(int k=0;k<12;++k) assert(actors[k].refs.RefCount==1);
    }
    printf("00d75060_TEST PASS (4096 cases, %d full paths)\n",full);
    return 0;
}
