#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <new>
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CRGBCOLOUR_CTOR3_FORCEINLINE
#define FABLE_RETAIL_ARENA_ORIGINAL_GETTER_CHAIN_PASS25
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NSCRIPT
// The gift lookup calls CDefString::GetString out of line.
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_GETSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include <stdlib.h>
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CRGBColour.h"
#include "engine/EMusicSetType.h"
#include "engine/ECutsceneBehaviour.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_ArenaScript.h"
#include "engine/CArenaRoundDef.h"
#include "engine/CArenaWaveDef.h"
#include "engine/CArenaCreatureDef.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CTimer.h"
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
extern CGameScriptInterfaceBase* pDSTGame;                 // 0x0143E8F8
extern CDefPointer<const CScriptDef> pGlobalScriptDef;     // 0x0143E90C
long FABLE_FASTCALL GFCharStringToInt(const CCharString&); // 0x0099E7F0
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

typedef NScript::CQ_ArenaScript Quest;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
typedef std::vector<CScriptThing> Things;
CGameScriptInterfaceBase* pDSTGame;
CDefPointer<const CScriptDef> pGlobalScriptDef;
C3DVector CScriptThing::NullCoord;
CCharString CScriptThing::NullString("");
namespace {
template<class T,int N=1> union Image {
    double align;
    unsigned char data[sizeof(T)*N];
    T* ptr(){return reinterpret_cast<T*>(data);}
};
Image<Quest> image;
Image<CScriptDef> definition;
Image<CArenaRoundDef,8> roundData;
Image<CArenaWaveDef,2> waveData;
Image<CArenaCreatureDef,3> creatureData;
Image<CDefString,3> rewards;
Quest* quest;
struct Game{void** table;};
void* slots[698];
Game game={slots};
unsigned char thread[64];
CScriptThing* hero;
int roundIndex,waveIndex,shortWave,existing,spawns,positive,extra,loaded,points,finish,ally,accepted,wait,valid,empty,omit;
int checks,stopAt,frames,strings,objects,tests,registered,expired,door,countdown,lines,delaying,spawned,paused,displayed;
int assigned,heroTargets,allyTargets,targets,tracked,removed,turn,extras,gifts,rotations,music,prize,control,movie,released;
int attempts,asked,answer,paid,active,faded,pauses,queries;
int counts[3],pending[3],initial[3],spawnAt[10];
const char* names[]={"ENEMY_A","ENEMY_B","ENEMY_C"};
const char* hud[]={"COUNTER_A","COUNTER_B","COUNTER_C"};
const char* items[]={"GIFT_A","GIFT_B","GIFT_C"};
const char* text(const CCharString& s){return *reinterpret_cast<const char* const*>(&s);}
bool eq(const CCharString& s,const char* p){return !strcmp(text(s),p);}
struct Actor: CScriptThing {
    int index;
    CCPPointerInfo info;
    const char* data;
    C3DVector pos;
    Actor():info(1,0,0){info.Data=this;}
    virtual bool IsAlive() const {return index!=4 || ally!=0;}
    virtual const C3DVector& GetPos() const {return pos;}
    virtual CCharString GetDataString() const {return CCharString(data);}
};
Actor* actors;
void point(CScriptThing& t,int n){
    assert(!t.PImp.Info && n>0 && n<40);
    t.PImp.Info=&actors[n].info;t.PImp.Data=&actors[n];++t.PImp.Info->RefCount;
}
int id(const CScriptThing& t){return t.PImp.Data?static_cast<Actor*>(t.PImp.Data)->index:0;}
CScriptThing* put(CScriptThing* out,int n){new(out) CScriptThing;if(n)point(*out,n);return out;}
}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseObject::CBaseObject():IntelligentPointer(0){++objects;}
inline CBaseObject::~CBaseObject(){assert(--objects>=0);}
inline void CBaseObject::Validate() const {abort();}
inline CScriptThing::CScriptThing(){}
inline CScriptThing::~CScriptThing(){}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CScriptThing::CScriptThing(const CScriptThing& other):CBaseClass(other),PImp(other.PImp){}
#endif
inline CScriptThing& CScriptThing::operator=(const CScriptThing& t){PImp=t.PImp;return *this;}
inline CCharString CScriptThing::GetDataString() const {return PImp.IsNull()?NullString:PImp->GetDataString();}
inline const C3DVector& CScriptThing::GetPos() const {return PImp.IsNull()?NullCoord:PImp->GetPos();}
inline bool CScriptThing::IsAlive() const {return !PImp.IsNull() && PImp->IsAlive();}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::CCharString(const CCharString& k):PStringData(0){*reinterpret_cast<const char**>(this)=text(k);++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
inline long FABLE_FASTCALL GFCharStringToInt(const CCharString& t){return atoi(text(t));}
inline CCharString CDefString::GetString() const {
    int n=this-rewards.ptr();assert(n>=0 && n<3);return CCharString(items[n]);
}
inline void C3DVector::RotateXY(float angle){
    assert(angle>=0 && angle<1 && X==14 && Y==0 && Z==5 && !rotations++);X=0;Y=14;
}
inline void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
inline bool Handle::IsPerformingScriptTask() const {abort();}
inline bool Handle::IsValid() const {assert(paused);return valid!=0;}
inline void Handle::Release(){assert(paused && valid && !released++);}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating(){assert(this==quest && ++checks<500);return checks==stopAt;}
#endif
#ifndef FABLE_TEST_WITH_MUSIC_OWNER
inline EMusicSetType Quest::GetFanfareMusic(int n){assert(this==quest && n>=0 && n<10);return MUSIC_SET_ARENA_FANFARE_01;}
#endif
inline void Quest::GivePrizeFund(){assert(this==quest && music==2 && !prize++);}
inline CCharString Quest::GetEndRoundQuestion(){assert(this==quest && paused);return CCharString("NEXT_ROUND");}
namespace {
void FABLE_FASTCALL step(Game* g,void*){
    assert(g==&game && ++frames<90);
    if(door)--door;
    if(displayed==1){
        ++turn;
        if(turn==1 && extra){quest->ExtraCreatures=extra;quest->TotalCreatures[0]+=extra;++extras;}
        else for(int i=0;i<3;++i)if(quest->TotalCreatures[i]>0)--quest->TotalCreatures[i];
    }
}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*){assert(g==&game);return hero;}
CScriptThing* FABLE_FASTCALL find(Game* g,void*,CScriptThing* out,const CCharString& k){
    assert(g==&game);
    if(eq(k,"ARENA_SpawnPoint"))return put(out,1);
    if(eq(k,"BigCreatureSpawnPoint"))return put(out,2);
    if(eq(k,"WhisperAlly"))return put(out,4);
    assert(eq(k,"ARENA_CentrePoint"));return put(out,3);
}
CScriptThing* FABLE_FASTCALL farthest(Game* g,void*,CScriptThing* out,const CScriptThing& t,const CCharString& k){
    assert(g==&game && &t==hero && eq(k,"ArenaSpawn"));return put(out,positive<0?0:5+positive);
}
long FABLE_FASTCALL collect(Game* g,void*,const CCharString& k,Things& v){
    assert(g==&game && v.empty());
    const char* keys[]={"MultipleBigCreatureSpawnPoint","ArenaSpawn","ArenaEnemy"};
    assert(queries<3 && eq(k,keys[queries]));
    int n=queries==0?3:queries==1?spawns:existing;
    for(int j=0;j<n;++j){
        CScriptThing t;
        if(queries==2)point(t,25+j);
        else if(!(omit && j==1))point(t,(queries?5:10)+j);
        v.push_back(t);
    }
    ++queries;return n;
}
long FABLE_FASTCALL acquire(Game* g,void*){assert(g==&game && !registered++);return 23;}
void FABLE_FASTCALL closeTimer(Game* g,void*,long i){assert(g==&game && i==23 && registered && !expired++);}
void FABLE_FASTCALL set(Game* g,void*,long i,long v){assert(g==&game && i==23 && !door && v==2);++countdown;door=v;}
long FABLE_FASTCALL get(Game* g,void*,long i){assert(g==&game && i==23 && !expired);return door;}
void FABLE_FASTCALL delay(Game* g,void*,long f){assert(g==&game && f==1 && !delaying++);}
void FABLE_FASTCALL reset(Game* g,void*){assert(g==&game && delaying--==1);}
CScriptThing* spawn(Game* g,CScriptThing* out,const CCharString& type,const C3DVector& p,const CCharString& name,bool exact){
    assert(g==&game && delaying && eq(name,"ArenaEnemy") && exact==(roundIndex==3));
    int i=0;while(i<3 && !eq(type,names[i]))++i;assert(i<3 && spawned<10);
    ++counts[i];spawnAt[spawned]=int(p.X);return put(out,15+spawned++);
}
CScriptThing* FABLE_FASTCALL create(Game* g,void*,CScriptThing* out,const CCharString& type,const C3DVector& p,const CCharString& name,bool b){
    assert(b);return spawn(g,out,type,p,name,true);
}
CScriptThing* FABLE_FASTCALL nearPoint(Game* g,void*,CScriptThing* out,const CCharString& type,const C3DVector& p,float r,const CCharString& name,bool b){
    assert(!b && r==1);return spawn(g,out,type,p,name,false);
}
void FABLE_FASTCALL behavior(Game* g,void*,const CScriptThing& t,ECutsceneBehaviour b){
    assert(g==&game && b==CUTSCENE_BEHAVIOUR_PAUSED && !delaying && (id(t)>0 || omit));++assigned;
}
void FABLE_FASTCALL target(Game* g,void*,const CScriptThing&,const CScriptThing& t){
    assert(g==&game && ++targets==assigned);
    if(&t==hero)++heroTargets;else {assert(id(t)==4 && ally && roundIndex<=4);++allyTargets;}
}
long FABLE_FASTCALL add(Game* g,void*,const CCharString& k,long n,float scale){
    assert(g==&game && scale==1);
    int i=0;while(i<3 && !eq(k,hud[i]))++i;
    assert(i<3 && !pending[i] && n==initial[i]+(i==0 && extras?extra:0));
    ++tracked;return pending[i]=41+i;
}
void FABLE_FASTCALL update(Game* g,void*,long index,long n,long delta){
    int i=index-41;assert(g==&game && i>=0 && i<3 && pending[i]==index && n==quest->TotalCreatures[i] && delta==-1);
}
void FABLE_FASTCALL removeCounter(Game* g,void*,long index){
    int i=index-41;assert(g==&game && i>=0 && i<3 && pending[i]==index);pending[i]=0;++removed;
}
void FABLE_FASTCALL display(Game* g,void*,bool on){assert(g==&game && on==(!displayed) && ++displayed<=2);}
bool FABLE_FASTCALL inArena(Game* g,void*,const CCharString& k){assert(g==&game && eq(k,"Arena") && displayed==1);return loaded!=0;}
long FABLE_FASTCALL beginChat(Game* g,void*,const CScriptThing& t,bool a,bool b){
    assert(g==&game && &t==hero && !a && !b);return 15;
}
void FABLE_FASTCALL say(Game* g,void*,long i,const CCharString& k,bool b,const CScriptThing& t,const CScriptThing& other){
    assert(g==&game && i==15 && !b && &t==hero && &other==hero);
    if(paid){assert(eq(k,"TEXT_QST_005_V2_ARENA_KEEPER_RETURN"));return;}
    const char* keys[]={"THREE","TWO","ONE","GO"};char expected[96];
    assert(lines<4 && !door);sprintf(expected,"TEXT_QST_005_V2_ARENA_KEEPER_COUNTDOWN_%s",keys[lines++]);
    assert(eq(k,expected));
}
CScriptThing* FABLE_FASTCALL gift(Game* g,void*,CScriptThing* out,const CCharString& k,const C3DVector& p,const CCharString& name){
    assert(g==&game && !gifts++ && rotations==1 && eq(name,"") && (eq(k,items[0]) || eq(k,items[1]) || eq(k,items[2])));
    assert(p.X==3 && p.Y==14 && p.Z==5);return put(out,31);
}
void FABLE_FASTCALL pauseFor(Game* g,void*,float seconds){
    assert(g==&game && seconds==(pauses==0?1.f:pauses==1?5.f:0.5f));++pauses;
}
void FABLE_FASTCALL play(Game* g,void*,EMusicSetType m,bool a,bool b){
    assert(g==&game && !a && !b && !music++ && pauses==1);
    assert(m>=MUSIC_SET_ARENA_FANFARE_01 && m<=MUSIC_SET_ARENA_FANFARE_10);
}
void FABLE_FASTCALL silence(Game* g,void*,bool b){assert(g==&game && !b && music++==1 && pauses==2);}
bool FABLE_FASTCALL controlled(Game* g,void*){assert(g==&game && prize);return control++>=wait;}
void FABLE_FASTCALL begin(Game* g,void*,const CCharString& key,Movie&){assert(g==&game && !*text(key) && !movie++);}
void FABLE_FASTCALL freeze(Game* g,void*,bool b){assert(g==&game && int(b)!=paused);paused=b;}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing& t,Handle&,EScriptAIPriority p){
    assert(g==&game && &t==hero && p==SCRIPT_AI_PRIORITY_HIGHEST && paused);return attempts++>=wait;
}
void FABLE_FASTCALL ask(Game* g,void*,const CCharString& q,const CCharString& yes,const CCharString& no,const CCharString& blank,bool flag){
    assert(g==&game && flag && !asked++ && eq(q,"NEXT_ROUND") && eq(blank,"") && paused);
    assert(eq(yes,"TEXT_QST_005_V2_ARENA_END_ROUND_QUESTION_YES") && eq(no,"TEXT_QST_005_V2_ARENA_END_ROUND_QUESTION_NO"));
}
long FABLE_FASTCALL reply(Game* g,void*){assert(g==&game && asked);return answer++<wait?-1:accepted;}
void FABLE_FASTCALL pay(Game* g,void*,long gold){assert(g==&game && gold==271 && !paid++ && quest->PlayerLeaving);}
bool FABLE_FASTCALL chatting(Game* g,void*,long id){assert(g==&game && id==15 && paid);return active++<wait;}
bool FABLE_FASTCALL fade(Game* g,void*,float a,float b,CRGBColour c){
    const unsigned char* rgb=reinterpret_cast<const unsigned char*>(&c);
    assert(g==&game && a==.5f && b==.5f && !rgb[0] && !rgb[1] && !rgb[2] && !faded++);return true;
}
// Non-owning views over the fixed test definitions. Only the function's own
// temporary vectors allocate or release storage through STLport.
template<class T> void view(std::vector<T>& v,T* p,int count){
    assert(sizeof(v)==3*sizeof(T*));
    T** f=reinterpret_cast<T**>(&v);f[0]=p;f[1]=f[2]=p+count;
}
int one(int cancel){
    stopAt=cancel;checks=frames=registered=expired=door=countdown=lines=delaying=spawned=paused=displayed=0;
    assigned=heroTargets=allyTargets=targets=tracked=removed=turn=extras=gifts=rotations=music=prize=control=movie=released=0;
    attempts=asked=answer=paid=active=faded=pauses=queries=0;
    for(int z=0;z<40;++z)assert(actors[z].info.RefCount==1);
    quest->ArenaRound=roundIndex;quest->ArenaRoundWave=waveIndex;quest->NewCrowdPoints=points;
    quest->ExtraCreatures=0;quest->GoldMultiplier=9;quest->GoldTotal=271;
    quest->PlayerLeaving=false;quest->PauseCrowdChecker=true;
    memset(quest->ArenaSpawnNeeded,0,sizeof(quest->ArenaSpawnNeeded));
    CArenaRoundDef& r=roundData.ptr()[roundIndex];r.NumWaves=waveIndex+(finish?1:2);
    view(r.Waves,waveData.ptr(),2);
    CArenaWaveDef& w=waveData.ptr()[waveIndex];w.ShortWave=shortWave!=0;
    view(w.Creatures,creatureData.ptr(),3);w.NumWaveCreatures=empty?0:3;
    bool first=!roundIndex && !waveIndex;
    bool reuse=first && existing;
    for(int i=0;i<3;++i){
        counts[i]=pending[i]=quest->TotalCreatures[i]=0;
        initial[i]=reuse?(i?0:existing):empty?0:creatureData.ptr()[i].NumCreatures;
    }
    int live=strings;
    srand(205+points+roundIndex+spawns);
    quest->PlayWave();
    assert(!objects && live==strings && !paused && expired==1 && registered==1 && !delaying);
    for(int j=0;j<40;++j)assert(actors[j].info.RefCount==1);
    if(cancel)assert(checks==cancel);
    else{
        assert(queries==3 && displayed==2 && tracked==removed && quest->PauseCrowdChecker);
        assert(lines==(!shortWave && !first?4:0) && countdown==(lines?3:0));
        assert(quest->ArenaRound==roundIndex+finish && quest->ArenaRoundWave==(finish?0:waveIndex+1));
        assert(assigned==targets && targets==heroTargets+allyTargets && !quest->ExtraCreatures);
        for(int i=0;i<3;++i){
            assert(!pending[i] && !quest->TotalCreatures[i]);
            if(!omit)assert(counts[i]==(reuse?0:initial[i]));
        }
        if(!omit && !reuse && !empty){
            int at=0;
            for(int group=0;group<3;++group)for(int j=0;j<initial[group];++j){
                int p=positive<0?0:positive;
                int offset=(at%2)?-(at+1)/2:at/2;
                int spot=(p+offset+spawns*4)%spawns;
                if(roundIndex>4)assert(spawnAt[at]==(spawns==1?2:10+j));
                else assert(spawnAt[at]==5+spot && quest->ArenaSpawnNeeded[spot]);
                ++at;
            }
            assert(spawned==at);
        }
        bool question=finish && roundIndex<7;
        assert(asked==int(question) && paid==int(question && !accepted));
        assert(quest->GoldTotal==(paid?0:271) && quest->GoldMultiplier==9+(question && accepted));
        assert(quest->PlayerLeaving==((turn && !loaded) || paid));
        assert(faded==finish && movie==finish && prize==finish && pauses==3*finish);
        assert(released==valid*finish && gifts==int(finish && points>=100));
    }
    ++tests;return checks;
}
}
template<class T> static void require(T p){assert(p!=0);}
int main(){
    require(&CScriptBase::IsActiveThreadTerminating);require(&CDefString::GetString);
    require(&Quest::GetFanfareMusic);require(&Quest::GivePrizeFund);require(&Quest::GetEndRoundQuestion);
    require(&Handle::IsValid);require(&Handle::Release);require(&GFCharStringToInt);
    require(&C3DVector::RotateXY);require(&CScriptThing::operator=);
    {Movie m;Handle h;CCharString v(""),w(v);}
    slots[7]=(void*)step;slots[8]=(void*)start;slots[11]=(void*)inArena;slots[39]=(void*)reply;
    slots[70]=(void*)getHero;slots[72]=(void*)find;slots[75]=(void*)collect;slots[78]=(void*)farthest;
    slots[87]=(void*)acquire;slots[88]=(void*)closeTimer;slots[89]=(void*)set;slots[90]=(void*)get;
    slots[91]=(void*)create;slots[92]=(void*)nearPoint;slots[95]=(void*)delay;slots[96]=(void*)reset;slots[98]=(void*)gift;
    slots[114]=(void*)ask;slots[126]=(void*)pay;slots[321]=(void*)display;slots[329]=(void*)add;
    slots[336]=(void*)update;slots[338]=(void*)removeCounter;slots[364]=(void*)beginChat;slots[366]=(void*)say;
    slots[368]=(void*)chatting;slots[370]=(void*)begin;slots[373]=(void*)fade;slots[376]=(void*)pauseFor;
    slots[379]=(void*)freeze;slots[394]=(void*)controlled;slots[451]=(void*)target;slots[512]=(void*)behavior;
    slots[696]=(void*)play;slots[697]=(void*)silence;
    quest=image.ptr();
    *reinterpret_cast<Game**>(image.data+0x40)=&game;
    *reinterpret_cast<void**>(image.data+0x2c)=thread;
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=definition.ptr();
    view(quest->Rounds,roundData.ptr(),8);
    view(definition.ptr()->RewardObjects,rewards.ptr(),3);
    for(int i=0;i<3;++i){
        CArenaCreatureDef& c=creatureData.ptr()[i];
        new(&c.CreatureType) CCharString(names[i]);new(&c.HUDType) CCharString(hud[i]);c.NumCreatures=3-i;
    }
    Actor all[40];actors=all;CScriptThing player;hero=&player;
    const char* numbers[]={"0","1","2","3","4"};
    for(int n=0;n<40;++n){
        all[n].index=n;all[n].pos.X=float(n);all[n].pos.Y=all[n].pos.Z=0;
        all[n].data=n>=5 && n<15?numbers[n%5]:"";
    }
    for(roundIndex=0;roundIndex<8;++roundIndex)for(int scenario=0;scenario<64;++scenario){
        finish=scenario&1;accepted=(scenario>>1)&1;shortWave=(scenario>>2)&1;
        waveIndex=(scenario>>3)&1;ally=(scenario>>4)&1;valid=(scenario>>5)&1;
        loaded=scenario%5!=0;spawns=scenario%3==1?1:4;
        positive=scenario%7==2?-1:scenario%spawns;
        existing=scenario%4==1?2:0;
        extra=scenario%6==0?2:0;wait=scenario%3;
        int score[]={-1,0,99,100,500,700,120};points=score[scenario%7];
        empty=scenario%13==2;omit=scenario%11==3;
        int total=one(0);
#ifndef FABLE_TEST_WITH_THREAD_OWNER
        for(int stop=1;stop<=total;++stop)one(stop);
#endif
    }
    for(int j=0;j<3;++j){
        creatureData.ptr()[j].CreatureType.~CCharString();creatureData.ptr()[j].HUDType.~CCharString();
    }
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=0;
    printf("00f1eed0_TEST PASS %d wave, creature, reward and dialogue cases\n",tests);return 0;
}
