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
#define FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_DEATH_WATCH_PASS32
#define FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_GETREGIONIDFORREGION
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"
#include "engine/CV_AssassinAttacksScript.h"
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

typedef NScript::CV_AssassinAttacksScript Quest;
namespace {
union Image { double alignment; unsigned char bytes[sizeof(Quest)]; } script;
void* interfaceTable[920];
void* actorTable[920];
struct Interface { void** table; } game={interfaceTable};
struct Actor {
    void** table; int state; CCPPointerInfo refs;
    Actor():table(0),state(0),refs(1,0,0) { refs.Data=this; }
} actors[3];
struct Text { const char* value; unsigned long length, capacity, padding[2]; };

Text dictionary[]={{"SCRIPT_NAME_HERO",16},{"CIVILIAN",8},{"BANDIT",6},{"REGION",6},{"QUEST",5},{"OBJECT_QUEST_CARD_ASSASSIN_ATTACKS",34}};
int strings,steps,stop,frames,delay,kind,credits,awards,region,experience,regionReads;
const CCharString* killerName;
const CCharString* regionName;
bool alive;
bool equal(const CCharString& text,int id) {
    const void* data=0; memcpy(&data,&text,sizeof(data)); return data==&dictionary[id];
}
void attach(CScriptThing& handle,Actor& actor) {
    actor.table=actorTable;
    handle.PImp.Data=reinterpret_cast<CScriptThing*>(&actor);
    handle.PImp.Info=&actor.refs;
    ++actor.refs.RefCount;
}
void FABLE_FASTCALL frame(Interface* self,void*) {
    assert(self==&game && frames<delay);
    ++frames;
}
bool FABLE_FASTCALL living(Actor* actor,void*) {
    assert(actor==actors);
    return alive;
}
bool FABLE_FASTCALL missing(Actor* actor,void*) {
    assert(actor==actors+1); return false;
}
CCharString* FABLE_FASTCALL getDef(Actor* actor,void*,CCharString* out) {
    assert(actor==actors); return new(out) CCharString("BANDIT");
}
const CCharString& FABLE_FASTCALL nameOf(Actor* actor,void*) {
    assert(actor==actors+1); return *killerName;
}
CScriptThing* FABLE_FASTCALL query(Actor* actor,void*,CScriptThing* out) {
    assert(actor==actors); new(out) CScriptThing;
    if (frames==delay) attach(*out,actors[1]);
    return out;
}
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CCharString::CCharString():PStringData(0) { ++strings; }
inline CCharString::CCharString(const CCharString& other):PStringData(other.PStringData) { ++strings; }
inline CCharString::CCharString(const char* text,long length):PStringData(0) {
    assert(length==-1);
    if (!*text) { ++strings; return; }
    for(int i=0;i<6;++i)
        if(!strcmp(text,dictionary[i].value)) PStringData=reinterpret_cast<CCharStringData*>(&dictionary[i]);
    assert(PStringData);
    ++strings;
}
inline CCharString::~CCharString() { assert(strings>0); --strings; }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
CCharString CScriptThing::NullString;
#endif

inline bool CScriptBase::IsActiveThreadTerminating() {
    assert((void*)this==script.bytes && steps<32);
    return ++steps>=stop;
}
template<class T> static void requireActive(T fn) { assert(fn!=0); }

CDefPointer<const CScriptDef> pGlobalScriptDef;
inline const CCharString& CCharString::operator=(const CCharString& other) {
    PStringData=other.PStringData; return *this;
}
inline Quest::AA_LocationIdentifier Quest::GetRegionIdForRegion(CCharString text) {
    assert((void*)this==script.bytes && equal(text,3));
    ++regionReads;
    return static_cast<AA_LocationIdentifier>(region);
}
static const CCharString& FABLE_FASTCALL getRegion(Interface* self,void*) {
    assert(self==&game); return *regionName;
}
static CCharString* FABLE_FASTCALL getQuest(Interface* self,void*,CCharString* out) {
    assert(self==&game); return new(out) CCharString("QUEST");
}
static void FABLE_FASTCALL card(Interface* self,void*,const CCharString& item,const CCharString& quest,bool notify) {
    assert(self==&game && equal(item,5) && equal(quest,4) && notify); ++awards;
}
static void FABLE_FASTCALL giveXP(Interface* self,void*,long amount) {
    assert(self==&game && amount==experience && credits==0); ++credits;
}

int main() {
    interfaceTable[7]=(void*)frame;
    actorTable[1]=(void*)nameOf;
    actorTable[2]=(void*)getDef;
    actorTable[19]=(void*)query;
    actorTable[75]=(void*)living;
    actorTable[77]=(void*)missing;
    Quest* owner=reinterpret_cast<Quest*>(script.bytes);
    assert(owner->IsActiveThreadTerminating());
    for (int k=0;k<6;++k) dictionary[k].length=strlen(dictionary[k].value);
    { CCharString x("BANDIT"); CCharString y(x); assert(equal(y,2)); }
    requireActive(&Quest::GetRegionIdForRegion);
    interfaceTable[15]=(void*)getRegion;
    interfaceTable[128]=(void*)giveXP;
    interfaceTable[295]=(void*)card;
    interfaceTable[655]=(void*)getQuest;
    union { double align; unsigned char bytes[sizeof(CScriptDef)]; } info;
    CScriptDef* def=reinterpret_cast<CScriptDef*>(info.bytes);
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=def;
    { CCharString first,second; first=second; }
    const int baseline=strings;
    for(int n=0;n<4096;++n) {
        memset(&script,0,sizeof(script));
        *reinterpret_cast<void**>(script.bytes+0x40)=&game;
        kind=n&1;
        delay=(n/2)%6;
        stop=(n/12)%16+1;
        alive=(n&256)!=0;
        frames=steps=credits=awards=regionReads=0;
        region=n%5;
        def->AssassinExperience=experience=100+n;
        const bool given=(n&512)!=0;
        owner->GivenQuestCard=given;
        long storage[5]={0};
        long** vec=reinterpret_cast<long**>(&owner->RegionKillCounts);
        vec[0]=storage; vec[1]=vec[2]=storage+5;
        for(int j=0;j<5;++j) {owner->RegionInfo[j].count=10+j;owner->RegionInfo[j].assassinActive=true;}
        {
            CScriptThing actor;
            attach(actor,actors[0]);
            CCharString name(dictionary[kind].value),area("REGION");
            killerName=&name; regionName=&area;
            owner->WatchForAssassinDead(actor);
            bool reaches=(!delay || alive) && stop>delay+(given ? 3 : 4);
            bool earns=reaches && kind==0 && stop>delay+(given ? 4 : 5);
            assert(frames==(alive ? (stop<=delay ? stop-1 : delay) : 0));
            assert(credits==int(earns) && awards==int(reaches && !given) && regionReads==int(reaches));
            assert(owner->GivenQuestCard==(given || reaches));
            for(int m=0;m<5;++m) {
                bool changed=m==region && earns;
                assert(owner->RegionInfo[m].assassinActive==!(m==region && reaches));
                assert(owner->RegionInfo[m].count==10+m+int(changed));
                assert(storage[m]==(changed ? 11+m : 0));
            }
        }
        assert(actors[0].refs.RefCount==1 && actors[1].refs.RefCount==1 && strings==baseline);
    }
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=0;
    puts("00e39140_TEST PASS (4096 watcher cases)");
    return 0;
}
