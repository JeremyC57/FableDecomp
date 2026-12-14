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
#define FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_GUARDCOMMENT
#include "fable_string.h"
#include "engine/CQ_MinionClifftopChaseScript.h"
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
inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { return PImp.Data->GetCurrentStateGroupType(); }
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

typedef NScript::CQ_MinionClifftopChaseScript Quest;

namespace {
union Image { double alignment; unsigned char bytes[sizeof(Quest)]; } script;
void* interfaceTable[920];
void* actorTable[920];
struct Interface { void** table; } game={interfaceTable};
struct Actor {
    void** table; int state; CCPPointerInfo refs;
    Actor():table(0),state(0),refs(1,0,0) { refs.Data=this; }
} actors[5];
struct Text { const char* value; unsigned long length, capacity, padding[2]; };


Text pool[64];
char storage[64][160];
int used,strings,lines,people,first,second,who,heard,heroSide;
bool busy;
long now,timers[3],morality;
CScriptThing* player;
const char* tags[]={"_GOOD1","_EVIL2","_GOOD2","_EVIL1","HERO"};
char line[2][160];
int speakers[2],listeners[2],participants[2];
const char* read(const CCharString& text) {
    const Text* p=0; memcpy(&p,&text,sizeof(p));
    return p ? p->value : "";
}
int id(const CScriptThing& thing) {
    if (!thing.PImp.Data) return -1;
    for(int i=0;i<5;++i)
        if ((void*)thing.PImp.Data==&actors[i]) return i;
    abort(); return -1;
}
void attach(CScriptThing& handle,Actor& actor) {
    actor.table=actorTable;
    handle.PImp.Data=reinterpret_cast<CScriptThing*>(&actor);
    handle.PImp.Info=&actor.refs;
    ++actor.refs.RefCount;
}

int steps,stop,available,lookups;
bool exists;
bool FABLE_FASTCALL followers(Interface* gamePtr,void*,const CScriptThing& person,std::vector<CScriptThing>& out) {
    assert(gamePtr==&game && &person==player && !out.size());
    if(!available) return false;
    CScriptThing* list=static_cast<CScriptThing*>(malloc(sizeof(CScriptThing)*available));
    CScriptThing** vec=reinterpret_cast<CScriptThing**>(&out);
    vec[0]=list; vec[1]=vec[2]=list+available;
    for(int i=0;i<available;++i) {
        new(list+i) CScriptThing;
        actors[i].table=actorTable;
        list[i].PImp.Data=reinterpret_cast<CScriptThing*>(&actors[i]);
        list[i].PImp.Info=&actors[i].refs;
        ++actors[i].refs.RefCount;
    }
    return true;
}
bool FABLE_FASTCALL textExists(Interface*,void*,const CCharString& key) {
    assert(!lookups && strlen(read(key))<sizeof(line[1]));
    strcpy(line[1],read(key)); ++lookups;
    return exists;
}
CScriptThing& FABLE_FASTCALL hero(Interface*,void*) { return *player; }
long FABLE_FASTCALL start(Interface*,void*,const CScriptThing& actor,bool flag,bool more) {
    assert(!flag && !more && first==-1);
    first=id(actor);
    return 99;
}
void FABLE_FASTCALL add(Interface*,void*,long index,const CScriptThing& person) {
    assert(index==99 && people<2);
    participants[people++]=id(person);
}
void FABLE_FASTCALL say(Interface*,void*,long index,const CCharString& text,bool flag,
                       const CScriptThing& from,const CScriptThing& to) {
    assert(index==99 && !flag && lines<2 && strlen(read(text))<sizeof(line[0]));
    speakers[lines]=id(from); listeners[lines]=id(to);
    strcpy(line[lines++],read(text));
}
CCharString* FABLE_FASTCALL tag(Actor* self,void*,CCharString* out) {
    assert(self>=actors && self<actors+5);
    return new(out) CCharString(tags[self-actors]);
}
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CCharString::CCharString():PStringData(0) { ++strings; }
inline CCharString::CCharString(const CCharString& s):PStringData(s.PStringData) { ++strings; }
inline CCharString::CCharString(const char* text,long n):PStringData(0) {
    assert(n==-1 && used<64 && strlen(text)<160);
    Text& t=pool[used];
    t.value=strcpy(storage[used++],text);
    t.length=strlen(t.value);
    PStringData=reinterpret_cast<CCharStringData*>(&t);
    ++strings;
}
inline CCharString::~CCharString() { assert(strings>0); --strings; }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
CCharString CScriptThing::NullString;
#endif
inline const CCharString& CCharString::operator=(const CCharString& other) {
    PStringData=other.PStringData; return *this;
}
inline void CCharString::Truncate(unsigned long length) {
    assert(length<strlen(read(*this)));
    char buf[160]; strcpy(buf,read(*this)); buf[length]=0;
    *this=CCharString(buf);
}
static CCharString join(const char* a,const char* b) {
    char dst[160]; assert(strlen(a)+strlen(b)<sizeof(dst));
    strcpy(dst,a); strcat(dst,b); return CCharString(dst);
}
inline CCharString FABLE_FASTCALL operator+(const char* a,const CCharString& b) { return join(a,read(b)); }
inline CCharString FABLE_FASTCALL operator+(const CCharString& a,const char* b) { return join(read(a),b); }
inline CCharString FABLE_FASTCALL operator+(const CCharString& a,const CCharString& b) { return join(read(a),read(b)); }

inline bool CScriptBase::IsActiveThreadTerminating() {
    assert((void*)this==script.bytes);
    return ++steps>=stop;
}
int main() {
    actorTable[3]=(void*)tag;
    interfaceTable[70]=(void*)hero;
    interfaceTable[231]=(void*)followers;
    interfaceTable[358]=(void*)textExists;
    interfaceTable[364]=(void*)start;
    interfaceTable[365]=(void*)add;
    interfaceTable[366]=(void*)say;
    Quest* owner=reinterpret_cast<Quest*>(script.bytes);
    *reinterpret_cast<void**>(script.bytes+0x40)=&game;
    assert(owner->IsActiveThreadTerminating());
    {
        CCharString a("GO"),b(a),c;
        c="IDLE"+a+"_"+b;
        assert(!strcmp(read(c),"IDLEGO_GO"));
    }
    int baseline=strings,completed=0;
    for(int i=0;i<4096;++i) {
        available=i%5;
        exists=i/5%2!=0;
        stop=i/10%4+1;
        used=steps=lines=people=lookups=0;
        first=-1;
        srand(i+1); int selected=available ? rand()%available : -1; srand(i+1);
        {
            CScriptThing character;
            actors[4].table=actorTable;
            character.PImp.Data=reinterpret_cast<CScriptThing*>(&actors[4]);
            character.PImp.Info=&actors[4].refs;
            ++actors[4].refs.RefCount;
            player=&character;
            owner->GuardComment("CHASE");
        }
        const bool queried=available && stop>1;
        const bool speaks=queried && exists && stop>2;
        assert(lookups==int(queried) && people==int(speaks) && lines==people);
        assert(steps==(available ? 1+int(queried && exists) : 0));
        if(queried) {
            char expected[128];
            sprintf(expected,"TEXT_QST_067_%s_CHASE",tags[selected]);
            assert(!strcmp(line[1],expected));
        }
        if(speaks) {
            assert(first==selected && speakers[0]==first && listeners[0]==4 && participants[0]==4);
            assert(!strcmp(line[0],line[1])); ++completed;
        } else assert(first==-1);
        assert(strings==baseline);
        for(int j=0;j<5;++j) assert(actors[j].refs.RefCount==1);
    }
    printf("00da8970_TEST PASS (4096 cases, %d comments)\n",completed);
    return 0;
}
