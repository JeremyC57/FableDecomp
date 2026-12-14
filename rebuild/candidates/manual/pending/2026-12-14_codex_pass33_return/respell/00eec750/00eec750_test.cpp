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
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#endif
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_LEVEL_NOMASTER_ORIGINAL_REFERENCE_PASS29
#include "fable_string.h"
#include "engine/CGlobal_GiveHeroItemsFromRewardChestScript.h"
#include "engine/CIsThingConscious.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/TRet.h"

#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
CScriptThing::CScriptThing() {}
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
CScriptThing::~CScriptThing() {}
#endif
bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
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

const C3DVector& CScriptThing::GetPos() const { abort(); }
#endif

#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif

typedef NScript::CGlobal_GiveHeroItemsFromRewardChestScript Quest;
namespace {
Quest* script;
void* interfaceTable[920];
void* actorTable[920];
struct Interface { void** table; } game={interfaceTable};
struct Actor {
    void** table; int state; CCPPointerInfo refs;
    Actor():table(0),state(0),refs(1,0,0) { refs.Data=this; }
} actors[3];
struct Text { const char* value; unsigned long length, capacity, padding[2]; };


Text dictionary[]={{"CHEST",5},{"OBJECT_CHEST_REWARD_ON_DEATH",28},{"OTHER",5}};
int strings,steps,stop,frames,delay,clicks,controls,clicked,predicates,persistent;
int given,removed,displayed,ended,kind;
bool child,show;
CScriptThing* player;
bool equal(const CCharString& text,int id) {
    const void* data=0; memcpy(&data,&text,sizeof(data)); return data==&dictionary[id];
}
void attach(CScriptThing& handle,Actor& actor) {
    actor.table=actorTable;
    handle.PImp.Data=reinterpret_cast<CScriptThing*>(&actor);
    handle.PImp.Info=&actor.refs;
    ++actor.refs.RefCount;
}

void FABLE_FASTCALL advance(Interface* self,void*) {
    assert(self==&game && frames<10);
    ++frames;
}
CScriptThing& FABLE_FASTCALL hero(Interface*,void*) { return *player; }
bool FABLE_FASTCALL living(Actor* self,void*) {
    assert(self==actors);
    return kind>1;
}
CCharString* FABLE_FASTCALL definition(Actor* self,void*,CCharString* out) {
    assert(self==actors);
    return new(out) CCharString(dictionary[kind==3 ? 1 : 2].value);
}
CScriptThing* FABLE_FASTCALL target(Interface*,void*,CScriptThing* out) {
    assert(persistent==1);
    new(out) CScriptThing;
    if(kind) attach(*out,actors[0]);
    return out;
}
CCharString* FABLE_FASTCALL quest(Interface*,void*,CCharString* out) {
    return new(out) CCharString("CHEST");
}
void FABLE_FASTCALL persist(Interface*,void*,const CCharString& text,bool flag) {
    assert(!flag && equal(text,0)); ++persistent;
}
void FABLE_FASTCALL finish(Interface*,void*,const CCharString& text,unsigned long n) {
    assert(!n && equal(text,0)); ++ended;
}
bool FABLE_FASTCALL items(Interface*,void*,const CScriptThing& chest,bool flag) {
    assert(!flag && (void*)chest.PImp.Data==actors && !removed); ++given;
    return false;
}
void FABLE_FASTCALL removeChest(Interface*,void*,const CScriptThing& chest,bool a,bool b) {
    assert(!a && b && (void*)chest.PImp.Data==actors && given==1); ++removed;
}
bool FABLE_FASTCALL control(Interface*,void*) { return controls++>=delay; }
bool FABLE_FASTCALL isChild(Interface*,void*) { return child; }
bool FABLE_FASTCALL display(Interface*,void*,int category) {
    assert(category==10 && !child && kind==3); ++displayed;
    return show;
}
bool FABLE_FASTCALL past(Interface*,void*) { assert(displayed); return clicked++>=clicks; }
}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
#endif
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

CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CScriptBase::CScriptBase() {}
CScriptBase::~CScriptBase() {}
void CScriptBase::RegisterMain() {}
void CScriptBase::Main() { abort(); }
void CScriptBase::Init() {}
void CScriptBase::OnPersist(CPersistContext&) {}
void Quest::RegisterMain() {}
void Quest::Init() {}

inline bool CScriptBase::IsActiveThreadTerminating() {
    assert((void*)this==script && steps<32);
    return ++steps>=stop;
}
template<class T> static void requireActive(T fn) { assert(fn!=0); }

inline bool NScript::CIsThingConscious::operator()() const {
    return (void*)Thing.PImp.Data==actors+1;
}
inline NScript::CPredicateBase* NScript::CIsThingConscious::Clone() const { return 0; }
inline void CScriptBase::SetPredicate(const NScript::CPredicateBase& p) {
    typedef NScript::CIsThingConscious Check;
    const Check& test=static_cast<const Check&>(p);
    assert((void*)this==script && p() && !frames);
    assert(test.Check::operator()() && !test.Check::Clone());
    ++predicates;
}
int main() {
    actorTable[2]=(void*)definition; actorTable[75]=(void*)living;
    interfaceTable[7]=(void*)advance;
    interfaceTable[41]=(void*)past;
    interfaceTable[70]=(void*)hero;
    interfaceTable[108]=(void*)removeChest;
    interfaceTable[118]=(void*)display;
    interfaceTable[124]=(void*)items;
    interfaceTable[216]=(void*)isChild;
    interfaceTable[281]=(void*)finish;
    interfaceTable[290]=(void*)persist;
    interfaceTable[319]=(void*)target;
    interfaceTable[394]=(void*)control;
    interfaceTable[655]=(void*)quest;
    CGameScriptInterfaceBase& iface=*reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    script=static_cast<Quest*>(Quest::Alloc(0,iface));
    assert(script && &script->Game==&iface);
    requireActive(&CScriptBase::SetPredicate);
    requireActive(&NScript::CIsThingConscious::operator());
    requireActive(&NScript::CIsThingConscious::Clone);
    assert(script->IsActiveThreadTerminating());
    delete script;
    { CCharString s("CHEST"),copy(s); assert(equal(copy,0)); }
    { CScriptThing target; CScriptThing copy(target); assert(!copy.PImp.Data); }
    int baseline=strings;
    int completed=0;
    for(int n=0;n<4096;++n) {
        kind=n%4;
        child=(n&4)!=0;
        show=(n&8)!=0;
        delay=n/16%4;
        clicks=n/64%4;
        stop=n/256+1;
        frames=steps=controls=clicked=predicates=persistent=0;
        given=removed=displayed=ended=0;
        {
            CScriptThing character;
            attach(character,actors[1]); player=&character;
            script=static_cast<Quest*>(Quest::Alloc(0,iface));
            assert(script && &script->Game==&iface);
            script->Main();
            delete script;
        }
        int before=1+int(kind>=2)+int(kind==3);
        int after=before+delay+1;
        int tutorial=after+2;
        int last=kind!=3 ? after : child ? after+1 : !show ? tutorial : tutorial+clicks+2;
        int waits=stop>before ? stop-before : 0;
        int extra=kind==3 && !child && show && stop>tutorial+1 ? stop-tutorial-1 : 0;
        assert(frames==1+(waits<delay ? waits : delay)+(extra<clicks ? extra : clicks));
        assert(predicates==1 && persistent==int(stop>1));
        assert(given==int(kind>=2 && stop>before) && removed==given);
        assert(displayed==int(kind==3 && !child && stop>tutorial));
        assert(ended==int(stop>last));
        assert(strings==baseline && actors[0].refs.RefCount==1 && actors[1].refs.RefCount==1);
        completed+=ended;
    }
    printf("00eec750_TEST PASS (4096 cases, %d completed)\n",completed);
    return 0;
}
