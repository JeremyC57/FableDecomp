#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <new>
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_ENDGAME_HANDLE_ASSIGN_PASS32
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_EndGameScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_def_global.h"     // pGlobalScriptDef 0x0143E90C
inline bool CScriptThing::IsDead() const { return !IsAlive(); }
#include "engine/TRetVoid.h"
// Unused script slots are supplied only in the isolated test.
#ifndef FABLE_TEST_WITH_SCRIPT_SLOTS
inline void CScriptThing::DecrementScriptCounter() { abort(); }
inline bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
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
#endif

#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif
typedef NScript::CQ_EndGameScript Quest;
CDefPointer<const CScriptDef> pGlobalScriptDef;
C3DVector CScriptThing::NullCoord;
namespace {
union Image { double align; unsigned char bytes[sizeof(Quest)]; } image;
union Definition { double align; unsigned char bytes[sizeof(CScriptDef)]; } definition;
Quest* script=reinterpret_cast<Quest*>(image.bytes);
void* gameTable[377];
void* actorTable[79];
struct Interface { void** table; } game={gameTable};
struct Actor {
    void** table;
    CCPPointerInfo info;
    C3DVector pos;
    float angle;
    bool alive;
    Actor():table(actorTable),info(1,0,0),angle(0),alive(false) { info.Data=this; }
} markers[5],effects[5];
const char* names[]={"Particle1","Particle2","Particle3","Particle4","CentreParticle"};
const char* centres[]={"","GATEWAY_ACTIVE_TELEPORTER_01","GATEWAY_ACTIVE_TELEPORTER_02","GATEWAY_ACTIVE_TELEPORTER_03","TELEPORTER1"};
float levels[12];
int frames,limit,untilVisible,checks,stop,reads,strings,centreKind,pauses,spawns,removals;
int expectedMask[12],expectedCentre[12],expectedPause[12],expectedChanges[12];
static const char* text(const CCharString& value) {
    return *reinterpret_cast<const char* const*>(&value);
}
static CScriptThing* bind(CScriptThing* out,Actor& obj) {
    new(out) CScriptThing;
    out->PImp.Data=reinterpret_cast<CScriptThing*>(&obj);
    out->PImp.Info=&obj.info;
    ++obj.info.RefCount;
    return out;
}
static CScriptThing* FABLE_FASTCALL lookup(Interface* self,void*,CScriptThing* out,const CCharString& name) {
    assert(self==&game && reads<5 && !strcmp(text(name),names[reads]));
    return bind(out,markers[reads++]);
}
static const C3DVector& FABLE_FASTCALL position(Actor* who,void*) { return who->pos; }
static bool FABLE_FASTCALL alive(Actor* who,void*) { return who->alive; }
static float FABLE_FASTCALL angle(Actor* who,void*) { return who->angle; }
static CScriptThing* FABLE_FASTCALL create(Interface* self,void*,CScriptThing* out,const CCharString& kind,
    const C3DVector& pos,const CCharString& label,float facing,bool first,bool second) {
    assert(self==&game && !first && !second && !*text(label));
    int i=0;
    while(i<5 && &markers[i].pos!=&pos)++i;
    assert(i<5 && !effects[i].alive && facing==markers[i].angle);
    if(i==4) {
        centreKind=expectedCentre[frames];
        assert(centreKind && !strcmp(text(kind),centres[centreKind]));
    } else assert(!strcmp(text(kind),"GATEWAY_ACTIVE_01"));
    effects[i].alive=true;
    ++spawns;
    return bind(out,effects[i]);
}
static void FABLE_FASTCALL removeEffect(Interface* self,void*,const CScriptThing& target,bool first,bool second) {
    Actor* obj=reinterpret_cast<Actor*>(target.PImp.Data);
    assert(self==&game && obj>=effects && obj<effects+5 && obj->alive && !first && second);
    obj->alive=false;
    if(obj==effects+4) centreKind=0;
    ++removals;
}
static void FABLE_FASTCALL pause(Interface* self,void*,float duration) {
    assert(self==&game && duration==3.0f && effects[4].alive);
    ++pauses;
}
#ifdef FABLE_TEST_WITH_THREAD_OWNER
unsigned char state[64];
#endif
static void FABLE_FASTCALL advance(Interface* self,void*) {
    assert(self==&game && frames<limit);
    int mask=0;
    for(int i=0;i<5;++i) if(effects[i].alive) mask|=1<<i;
    assert(mask==expectedMask[frames] && centreKind==expectedCentre[frames]);
    assert(pauses==expectedPause[frames] && spawns+removals==expectedChanges[frames]);
    ++frames;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    state[5]=frames==limit || frames==stop;
#endif
    script->ShowUndeadBar=frames>=untilVisible;
    if(frames<limit) script->UndeadBar=levels[frames];
}
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CCharString::CCharString(const char* value,long length):PStringData(0) {
    assert(value && length==-1);
    *reinterpret_cast<const char**>(this)=value;
    ++strings;
}
inline CCharString::~CCharString() { assert(strings>0); --strings; }
#ifndef FABLE_TEST_WITH_EFFECT_METHODS
inline float CScriptThing::GetAngleXY() const { return PImp.Data ? PImp.Data->GetAngleXY() : 0.0f; }
inline bool CScriptThing::IsAlive() const { return PImp.Data && PImp.Data->IsAlive(); }
#endif
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating() {
    assert((void*)this==script);
    ++checks;
    assert(checks<150);
    return checks==stop || frames==limit;
}
#endif
static void plan() {
    int mask=0,kind=0,delays=0,changes=0;
    float previous=0.0f;
    for(int i=0;i<limit;++i) {
        if(i>=untilVisible && kind!=4 && levels[i]!=previous) {
            previous=levels[i];
            int next=previous>=40 ? 4 : previous>30 ? 3 : previous>20 ? 2 : previous>10 ? 1 : 0;
            if(next==4 && kind) ++delays;
            changes+=(next>kind ? next-kind : kind-next)+(kind!=0)+(next!=0);
            mask=next ? 16|((1<<next)-1) : 0;
            kind=next;
        }
        expectedMask[i]=mask;
        expectedCentre[i]=kind;
        expectedPause[i]=delays;
        expectedChanges[i]=changes;
    }
}
static int run(int cancel) {
    reads=checks=frames=pauses=spawns=removals=centreKind=0;
    stop=cancel;
    for(int i=0;i<5;++i) effects[i].alive=false;
    script->ShowUndeadBar=untilVisible==0;
    script->UndeadBar=levels[0];
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    state[5]=0;
#endif
    script->DoTheCoolEffects();
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    assert(!strings && frames==(cancel ? cancel : limit));
#else
    assert(!strings && (cancel ? checks==cancel : (frames==limit && reads==5)));
#endif
    for(int j=0;j<5;++j) assert(markers[j].info.RefCount==1 && effects[j].info.RefCount==1);
    return checks;
}
int main() {
    CScriptDef* rules=reinterpret_cast<CScriptDef*>(definition.bytes);
    rules->EndGame_Stage1FX=10; rules->EndGame_Stage2FX=20;
    rules->EndGame_Stage3FX=30; rules->EndGame_UpperBarLimit=40;
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=rules;
    script->Game=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    gameTable[7]=(void*)advance; gameTable[72]=(void*)lookup; gameTable[100]=(void*)create;
    gameTable[108]=(void*)removeEffect; gameTable[376]=(void*)pause;
    actorTable[6]=(void*)position; actorTable[10]=(void*)angle; actorTable[75]=(void*)alive;
    for(int i=0;i<5;++i) markers[i].angle=i==4 ? 0.0f : 0.25f*(1+i);
    { CCharString init("start"); CScriptThing empty; assert(!empty.PImp.Data); }
    limit=7;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    *reinterpret_cast<void**>(image.bytes+0x2c)=state;
#endif
    assert(!script->IsActiveThreadTerminating());
    const float samples[]={0,10,11,20,21,30,31,39,40,41};
    int cases=0;
    for(untilVisible=0;untilVisible<=2;++untilVisible)
    for(int x=0;x<10;++x)
    for(int y=0;y<10;++y) {
        levels[0]=levels[1]=levels[2]=samples[x];
        levels[3]=levels[4]=samples[y];
        levels[5]=40; levels[6]=0;
        plan();
        int last=run(0); ++cases;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
        // With a real process the fixture changes its state on frame boundaries.
        last=limit-1;
#endif
        for(int j=1;j<=last;++j) { run(j); ++cases; }
    }
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=0;
    printf("00d27d20_TEST PASS %d threshold, lifetime and interruption paths\n",cases);
    return 0;
}
