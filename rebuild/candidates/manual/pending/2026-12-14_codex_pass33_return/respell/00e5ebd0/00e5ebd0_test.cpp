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
#include "engine/CScriptThing.h"
#include "engine/CV_BodyGuardScript.h"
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

typedef NScript::CV_BodyGuardScript Quest;
typedef NScript::CQ_SunnyvaleMasterData Data;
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


union { double align; unsigned char bytes[sizeof(Data)]; } master;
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

void FABLE_FASTCALL setTimer(Interface* self,void*,long key,long value) {
    assert(self==&game && key>=0 && key<3);
    timers[key]=value;
}
long FABLE_FASTCALL getTimer(Interface* self,void*,long key) {
    assert(self==&game && key>=0 && key<3);
    return timers[key];
}
long FABLE_FASTCALL timeNow(Interface*,void*) { return now; }
long FABLE_FASTCALL fps(Interface*,void*) { return 30; }
long FABLE_FASTCALL category(Interface*,void*) { return morality; }
bool FABLE_FASTCALL active(Interface*,void*,long index) { assert(index==42); return busy; }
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
bool FABLE_FASTCALL living(Actor* self,void*) { return self->state!=0; }
long FABLE_FASTCALL state(Actor* self,void*) { return self->state; }
bool FABLE_FASTCALL same(Actor* self,void*,const CScriptThing& rhs) {
    return (void*)self==(const void*)&rhs;
}
}
CGameScriptInterfaceBase* pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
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

int main() {
    actorTable[3]=(void*)tag; actorTable[13]=(void*)state;
    actorTable[75]=(void*)living; actorTable[78]=(void*)same;
    interfaceTable[70]=(void*)hero; interfaceTable[89]=(void*)setTimer;
    interfaceTable[90]=(void*)getTimer; interfaceTable[158]=(void*)category;
    interfaceTable[364]=(void*)start; interfaceTable[365]=(void*)add;
    interfaceTable[366]=(void*)say; interfaceTable[368]=(void*)active;
    interfaceTable[653]=(void*)timeNow; interfaceTable[654]=(void*)fps;
    Quest* owner=reinterpret_cast<Quest*>(script.bytes);
    Data* data=reinterpret_cast<Data*>(master.bytes);
    {
        CCharString a("GO"),b(a),c;
        c="IDLE"+a+"_"+b;
        c.Truncate(4);
        assert(!strcmp(read(c),"IDLE"));
        CScriptThing x,y; x=y;
    }
    int baseline=strings;
    int paths=0;
    for(int n=0;n<4096;++n) {
        memset(&script,0,sizeof(script));
        memset(&master,0,sizeof(master));
        *reinterpret_cast<void**>(script.bytes+0x40)=&game;
        *reinterpret_cast<void**>(script.bytes+0x44)=data;
        owner->ConversationIndex=42;
        long keys[]={0,1,2};
        memcpy(&owner->HenchmanLastIdleChatTimer,keys,4);
        memcpy(&owner->HenchmanLastBoredChatTimer,keys+1,4);
        memcpy(&owner->CommentaryTimer,keys+2,4);
        used=lines=people=heard=0;
        first=who=-1;
        timers[2]=0;
        const int count=n%5;
        srand(n+1); const int pick=rand(),next=rand(); srand(n+1);
        {
            CScriptThing members[5],none;
            for(int i=0;i<5;++i) {
                attach(members[i],actors[i]);
                actors[i].state=2;
            }
            player=&members[4];
            CScriptThing** v=reinterpret_cast<CScriptThing**>(&owner->HenchmanList);
            v[0]=members; v[1]=members+count; v[2]=members+4;
            assert(owner->HenchmanList.size()==count);
            const int mode=n/5%4;
            busy=n/20%5==0;
            const int previous=data->HenchmanCommentaryState=n/100%4==0;
            const int requested=n/400%5-1;
            if(n&2048) actors[1].state=0;
            bool ok=count && !busy && !previous;
            bool result=owner->MakeHenchmanComment("CHAT",7,(Quest::EHENCHMAN_COMMENT)mode,
                                                  requested<0 ? none : members[requested]);
            assert(result==ok);
            assert(owner->ConversationIndex==(ok ? 99 : 42));
            assert(data->HenchmanCommentaryState==(ok ? 7 : previous));
            assert(timers[2]==(ok ? 5 : 0));
            if (!ok) assert(!lines && !people && first==-1);
            else {
                ++paths;
                int lead=pick%count,other=(lead+1)%count;
                if(requested>=0 && actors[requested].state && requested!=lead) {
                    other=lead; lead=requested;
                }
                bool pair=count>1 && mode!=2 && (mode!=3 || next%3==0);
                assert(first==lead && lines==(pair ? 2 : 1) && people==lines);
                assert(participants[people-1]==4 && speakers[0]==lead && listeners[0]==(pair ? other : 4));
                char expected[160];
                sprintf(expected,"TEXT_QST_016_BODYGUARD%s_CHAT",tags[lead]);
                assert(!strcmp(line[0],expected));
                if(pair) {
                    assert(participants[0]==other && speakers[1]==other && listeners[1]==lead);
                    sprintf(expected,"TEXT_QST_016_BODYGUARD%s_CHAT_RESPONSE%s",tags[other],
                            !actors[lead].state ? "" : lead%2 ? "_EVIL" : "_GOOD");
                    assert(!strcmp(line[1],expected));
                }
            }
        }
        for(int j=0;j<5;++j) assert(actors[j].refs.RefCount==1);
        assert(strings==baseline);
    }
    assert(paths>250);
    printf("00e5ebd0_TEST PASS (4096 cases, %d conversations)\n",paths);
    return 0;
}
