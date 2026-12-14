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
#define FABLE_RETAIL_TRAVELLING_HEROES_CONVERSATION_PASS33
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CScriptThing.h"
#include "engine/fable_script_def_global.h"
#include "engine/CV_TravellingHeroesScript.h"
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

typedef NScript::CV_TravellingHeroesScript Quest;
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


Text dictionary[]={{"NULL",4},{"Thunder",7},{"Whisper",7},{"Boy",3},{"Girl",4},{"Other",5},
                   {"Speaker",7},{"Dialog",6},{"Gesture",7},{"Wrong",5}};
int strings,steps,stop,frames,delay,kind,starts,parts,lines,pauses,played,removed;
float seconds;
CScriptThing* player;
void* animationTable[30];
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
    assert(self==&game && frames<delay);
    ++frames;
}
CScriptThing& FABLE_FASTCALL hero(Interface*,void*) { return *player; }
CScriptThing* FABLE_FASTCALL lookup(Interface*,void*,CScriptThing* out,const CCharString& key) {
    assert(equal(key,6));
    new(out) CScriptThing;
    attach(*out,actors[0]); return out;
}
long FABLE_FASTCALL beginDialog(Interface*,void*,const CScriptThing& speaker,bool a,bool b) {
    assert((void*)speaker.PImp.Data==actors && !a && !b && !starts);
    ++starts; return 712;
}
void FABLE_FASTCALL add(Interface*,void*,long id,const CScriptThing& person) {
    assert(id==712 && &person==player && starts); ++parts;
}
void FABLE_FASTCALL say(Interface*,void*,long id,const CCharString& text,bool a,
                       const CScriptThing& speaker,const CScriptThing& listener) {
    assert(id==712 && !a && parts && equal(text,7));
    assert((void*)speaker.PImp.Data==actors && &listener==player); ++lines;
}
void FABLE_FASTCALL waitForActor(Interface*,void*,float amount) {
    assert(lines && amount==seconds && kind>=1 && kind<=4);
    ++pauses;
}
void FABLE_FASTCALL animate(CScriptGameResourceObjectScriptedThingBase* self,void*,const CCharString& name,
                           bool a,bool b,bool c,bool d,bool e,bool f,bool g) {
    Quest* owner=reinterpret_cast<Quest*>(script.bytes);
    assert(self==(kind==3 ? &owner->seh_Boy : kind==4 ? &owner->seh_Girl : &owner->seh_Rival));
    assert(pauses && equal(name,8) && !a && b && !c && !d && !e && !f && g); ++played;
}
bool FABLE_FASTCALL active(Interface*,void*,long id) {
    assert(id==712 && lines); return frames<delay;
}
void FABLE_FASTCALL finish(Interface*,void*,long id,bool flag) {
    assert(id==712 && !flag && lines); ++removed;
}
template<class T> void point(void* vec,T* begin) {
    T** v=reinterpret_cast<T**>(vec);
    v[0]=begin; v[1]=v[2]=begin+2;
}
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CCharString::CCharString():PStringData(0) { ++strings; }
inline CCharString::CCharString(const CCharString& other):PStringData(other.PStringData) { ++strings; }
inline CCharString::CCharString(const char* text,long length):PStringData(0) {
    assert(length==-1);
    if (!*text) { ++strings; return; }
    for(int i=0;i<10;++i)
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
inline bool CCharString::operator!=(const char* rhs) const {
    return strcmp(reinterpret_cast<Text*>(PStringData)->value,rhs)!=0;
}
int main() {
    animationTable[18]=(void*)animate;
    interfaceTable[7]=(void*)advance;
    interfaceTable[70]=(void*)hero;
    interfaceTable[72]=(void*)lookup;
    interfaceTable[364]=(void*)beginDialog;
    interfaceTable[365]=(void*)add;
    interfaceTable[366]=(void*)say;
    interfaceTable[367]=(void*)finish;
    interfaceTable[368]=(void*)active;
    interfaceTable[376]=(void*)waitForActor;
    Quest* owner=reinterpret_cast<Quest*>(script.bytes);
    *reinterpret_cast<void**>(script.bytes+0x40)=&game;
    *reinterpret_cast<void***>(&owner->seh_Rival)=animationTable;
    *reinterpret_cast<void***>(&owner->seh_Boy)=animationTable;
    *reinterpret_cast<void***>(&owner->seh_Girl)=animationTable;
    union { double align; unsigned char bytes[sizeof(CScriptDef)]; } storage;
    CScriptDef* def=reinterpret_cast<CScriptDef*>(storage.bytes);
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=def;
    assert(owner->IsActiveThreadTerminating());
    { CCharString key("Thunder"),copy(key); assert(copy!="NULL"); }
    int baseline=strings,completed=0;
    for(int n=0;n<4096;++n) {
        frames=steps=starts=parts=lines=pauses=played=removed=0;
        kind=n%6;
        bool scene=owner->ThunderSceneStarted=(n/6%2)!=0;
        bool talking=owner->ThunderKidsTalking=(n/12%2)!=0;
        delay=n/24%6;
        stop=n/144%13+1;
        seconds=0.125f*(n%16);
        {
            CScriptThing character;
            attach(character,actors[1]); player=&character;
            CCharString speakers[2]={"Wrong","Speaker"},dialog[2]={"Wrong","Dialog"};
            CCharString roles[2]={"Wrong",dictionary[kind].value},animations[2]={"Wrong","Gesture"};
            float times[2]={-1,seconds};
            point(&def->TH_ThunderConv_Speaker,speakers);
            point(&def->TH_ThunderConv_Dialogue,dialog);
            point(&def->TH_ThunderConv_Actor,roles);
            point(&def->TH_ThunderConv_Animation,animations);
            point(&def->TH_ThunderConv_AnimDelay,times);
            owner->DoConversation(1);
        }
        const bool actor=kind>=1 && kind<=4;
        int before=actor ? (scene ? 3 : 4) : kind==0 ? 0 : 1;
        int waits=scene || talking ? 0 : delay;
        int possible=stop>before ? stop-before : 0;
        assert(starts==1 && parts==1 && lines==1);
        assert(pauses==int(actor && stop>3));
        assert(played==int(actor && !scene && stop>4));
        assert(frames==(possible<waits ? possible : waits));
        assert(removed==int(stop>before+waits+1));
        assert(strings==baseline && actors[0].refs.RefCount==1 && actors[1].refs.RefCount==1);
        completed+=removed;
    }
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=0;
    printf("00ee2a80_TEST PASS (4096 cases, %d completed)\n",completed);
    return 0;
}
