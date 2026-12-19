#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50



#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#ifdef FABLE_TEST_WITH_CAST
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#else
#define FABLE_RETAIL_STLP_MAP_OUTOFLINE_DTOR
#endif
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_SCRIPTED_HANDLE_ASSIGN_OWNER_PASS32
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#ifdef FABLE_TEST_WITH_THREAD_OWNER
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CSpawnedFuncBase.h"
static union { double align; unsigned char bytes[sizeof(CSpawnedFuncBase)]; } threadState;
static CSpawnedFuncBase* active = reinterpret_cast<CSpawnedFuncBase*>(threadState.bytes);
#endif
#include "engine/CScriptThing.h"

#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CRGBColour.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/CGameScriptInterfaceBase.h"

#include "engine/CWideScreenMagicPauseEntities.h"
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }
#endif
#include "engine/CQ_SunnyvaleMasterData.h"
#include "stlport/fable_map.h"

#include "engine/CQ_BanditCampBossBattleScript.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"
#include "engine/TRetVoid.h"


// Native test for ProcessHostageCutscenes. Link the separately compiled /O2 object.
// Unreached engine dependencies lead to a terminating test double.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Thing { void** table; void* data; void* info; };
struct Actor { void** table; int id; };
struct State {
    int frames, regions, checks, lookups, killedChecks, livingChecks, moralityCalls, creates, drops, baseDrops;
    int actorDrops;
    int loadAt, stop, victim, living, movie, movieDrops, pauseFlag, fades, pauses, scenes, removed, actorsStarted, banditQueries, createdLeader, assignedLeader;
    float morality;
};
static State run;
static unsigned long script[32], def[1024];
CDefPointer<const CScriptDef> pGlobalScriptDef;
static void* gs[500];
static void* thingSlots[100];
static void* game=gs;
static Actor actors[5];
static Thing hero;
static float pos[3]={1,2,3};
static int errors, cases;
static unsigned long nodes[3][10];
static int inserts,cameras,banditCount,assignedBandits;
static bool rescue,initialGate;
static void checkAt(bool state, int line)
{
    if (!state) {
        printf("line %d, drops %d, scripts %d, calls %d\n",line,run.baseDrops,run.actorsStarted,run.checks);
        ++errors;
    }
}
#define check(expr) checkAt((expr),__LINE__)
__declspec(noreturn) static void unobservedCall() { puts("unobserved engine call"); exit(3); }

inline CCharString::CCharString(const char* text,long length)
    : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(text)))
{
    check(length==-1); ++run.creates;
}
inline CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData) { ++run.creates; }
inline CCharString::~CCharString() { ++run.drops; }
inline bool CCharString::operator<(const CCharString& other) const
{
    return strcmp(reinterpret_cast<const char*>(PStringData),reinterpret_cast<const char*>(other.PStringData))<0;
}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating()
{
    check(static_cast<void*>(this)==script);
    return ++run.checks==run.stop;
}
#endif
inline bool CScriptThing::IsAlive() const
{
    ++run.livingChecks;
    return reinterpret_cast<Actor*>(PImp.Data)->id==run.living;
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() { ++run.baseDrops; }
inline CBaseObject::CBaseObject() : IntelligentPointer(0) {}
inline CBaseObject::CBaseObject(const CBaseObject& x) : IntelligentPointer(x.IntelligentPointer) {}
inline CBaseObject& CBaseObject::operator=(const CBaseObject& x)
{
    IntelligentPointer=x.IntelligentPointer;
    return *this;
}
inline CBaseObject::~CBaseObject() {}
inline void CBaseObject::Validate() const { unobservedCall(); }

static Thing* __fastcall dropThing(Thing* t,void*,unsigned flags) {check(flags==0);++run.baseDrops;return t;}
static void __fastcall frame(void* self,void*) { check(self==&game); ++run.frames;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    active->StopRunning = run.frames == run.stop;
#endif
}
static bool __fastcall region(void* self,void*,const char** name) {
    check(self==&game && strcmp(*name,"BanditCampCentre")==0); ++run.regions; return run.regions>=run.loadAt;
}
static Thing* __fastcall lookup(void* self,void*,Thing* result,const char** name) {
    static const char* wanted[]={"CampHostage2","CampHostage","Gate3Guard","DefensiveGuardLeader"};
    check(self==&game && run.lookups<4);
    check(strcmp(*name,wanted[run.lookups])==0);
    result->table=thingSlots; result->info=0; result->data=&actors[run.lookups++]; return result;
}
static bool __fastcall killed(Actor* self,void*,const char** name) {
    check(**name==0); ++run.killedChecks; return self->id==run.victim;
}

namespace std {
typedef pair<const CCharString, CScriptGameResourceObjectScriptedThingBase> CastEntry;
typedef _Rb_tree<CCharString, CastEntry, _Select1st<CastEntry>, less<CCharString>, allocator<CastEntry> > CastTree;
template<> inline CastTree::iterator CastTree::insert_unique(iterator, const CastEntry& entry)
{
    const char* keys[]={"HERO","HOST1","HOST2"};
    const char* key = *reinterpret_cast<const char* const*>(&entry.first);
    check(inserts<3 && strcmp(key,keys[inserts])==0);
    return iterator(reinterpret_cast<_Rb_tree_node<CastEntry>*>(nodes[inserts++]));
}
}
static void __fastcall fixCamera(void* self,void*,bool fix) {check(self==&game && fix==(cameras==0));++cameras;}
static void __fastcall giveMorality(void* self,void*,float value) {check(self==&game); ++run.moralityCalls; run.morality=value;}

struct MovieCount { long count; void (__fastcall* release)(void*); void* data; };
static int movieMarker;
static void __fastcall releaseActor(void* data) { check(data>=&actors[0] && data<&actors[3]); ++run.actorDrops; }
static void __fastcall releaseMovie(void* thing) { check(thing==&movieMarker); ++run.movieDrops; }

inline void __fastcall RunCutsceneMacro(const CCharString& label,
    std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>& actorsToUse,
    std::map<CCharString,bool>* flags, std::map<CCharString,CCharString>* named, bool skip,bool load) {
    const char* const* name = reinterpret_cast<const char* const*>(&label);
    check(!flags && !named && !skip && load && run.pauseFlag && run.movie==1);
    if(rescue) {
        check(strcmp(*name,initialGate?"CS_BANDITCAMP_HOSTAGEFREE_NOTOPEN":"CS_BANDITCAMP_HOSTAGEFREE")==0);
        check(inserts==3 && cameras==1);
        for(int i=0;i<3;++i) check(nodes[i][7]==reinterpret_cast<unsigned long>(&actors[i]) && reinterpret_cast<MovieCount*>(nodes[i][8])->count==2);
    } else check(strcmp(*name,"CS_BANDITCAMP_HOSTAGEKILL")==0);
    ++run.scenes;
}
static Thing* __fastcall getHero(void* self,void*) {check(self==&game);return &hero;}
static bool __fastcall startActor(void* self,void*,Thing* thing,void* handle,int priority) {
    check(self==&game && handle && priority==4);
    check(run.actorsStarted==0?thing==&hero:thing->data==&actors[run.actorsStarted-1]);
    MovieCount* info=new MovieCount;
    info->count=1; info->release=releaseActor; info->data=&actors[run.actorsStarted++];
    static_cast<void**>(handle)[2]=info->data;
    static_cast<void**>(handle)[3]=info;
    return true;
}
static void __fastcall movie(void* self,void*,const char** name,void* handle) {
    check(self==&game && **name==0 && handle); ++run.movie;
    MovieCount* info=new MovieCount;
    info->count=1; info->release=releaseMovie; info->data=&movieMarker;
    static_cast<void**>(handle)[2]=&movieMarker;
    static_cast<void**>(handle)[3]=info;
}
static void __fastcall pauseAll(void* self,void*,bool freeze) { check(self==&game && freeze!=(run.pauseFlag!=0));run.pauseFlag=freeze?1:0; }
static bool __fastcall fade(void* self,void*,float hold,float fadeTime,unsigned long colour) {
    check(self==&game && hold==0.5f && fadeTime==0.5f && colour==0xff000000u);++run.fades;return true;
}
static void __fastcall pause(void* self,void*,float time) {check(self==&game && time==1.0f);++run.pauses;}
static void __fastcall removeThing(void* self,void*,Thing* guard,bool first,bool second) {
    check(self==&game && guard->data==&actors[2] && !first && second); ++run.removed;
}
static int __fastcall bandits(void* self,void*,const char** name,Thing** list) {
    check(self==&game && strcmp(*name,"DefensiveGuardBandit")==0);++run.banditQueries;
    if (banditCount) {
        list[0]=static_cast<Thing*>(malloc(sizeof(Thing)*banditCount));
        list[1]=list[2]=list[0]+banditCount;
        for(int i=0;i<banditCount;++i) {list[0][i].table=thingSlots;list[0][i].data=&actors[i];list[0][i].info=0;}
    }
    return banditCount;
}
static float* __fastcall getPos(Thing* thing,void*) {check(thing->data==&actors[3]);return pos;}
static Thing* __fastcall spawn(void* self,void*,Thing* out,const char** def,float* point,const char** name,bool persistent) {
    check(self==&game && strcmp(*def,"CREATURE_BANDIT_LEADER_LEVEL2")==0 && point==pos && **name==0 && !persistent);
    out->info=0; out->data=&actors[4]; out->table=thingSlots; ++run.createdLeader; return out;
}
static void __fastcall giveTarget(void* self,void*,Thing* thing,Thing* target) {
    check(self==&game && target==&hero);
    if(thing->data==&actors[4]) ++run.assignedLeader;
    else {check(assignedBandits<banditCount && thing->data==&actors[assignedBandits]); ++assignedBandits;}
}

static void begin(int loadAt,int stop,int victim,int living,bool gate,bool rescued) {
    ++cases;
    memset(&run,0,sizeof(run)); memset(script,0,sizeof(script));
    script[0x40/4]=reinterpret_cast<unsigned long>(&game);
    reinterpret_cast<unsigned char*>(script)[0x4d]=gate;
    reinterpret_cast<unsigned char*>(script)[0x4e]=rescued;
    memset(nodes,0,sizeof(nodes)); inserts=cameras=assignedBandits=0; rescue=rescued;initialGate=gate;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    active->StopRunning = false;
    reinterpret_cast<CScriptBase*>(script)->PActiveThread = active;
#endif
    run.loadAt=loadAt; run.stop=stop; run.victim=victim; run.living=living;
    reinterpret_cast<NScript::CQ_BanditCampBossBattleScript*>(script)->ProcessHostageCutscenes();
    for(int i=0;i<inserts;++i) {
        MovieCount* info=reinterpret_cast<MovieCount*>(nodes[i][8]);
        check(info && info->count==1 && info->data==&actors[i]);
        if (info) { info->release(info->data); delete info; }
    }
    check(run.actorDrops==run.actorsStarted);
    check(run.creates==run.drops);
}
static void exerciseEmptyHandles();
template<class T> static void checkFixture(T fn) { check(fn != 0); }
int main() {
    checkFixture(&RunCutsceneMacro);
#ifndef FABLE_TEST_WITH_THREAD_OWNER
    checkFixture(&CScriptBase::IsActiveThreadTerminating);
#endif
    exerciseEmptyHandles();
    pGlobalScriptDef.Object=reinterpret_cast<CDefPointeeBase*>(def);
    for (int i=0;i<500;++i) gs[i]=(void*)unobservedCall;
    for (int j=0;j<100;++j) thingSlots[j]=(void*)unobservedCall;
    gs[7]=(void*)frame; gs[12]=(void*)region; gs[72]=(void*)lookup; gs[156]=(void*)giveMorality; thingSlots[18]=(void*)killed; thingSlots[0]=(void*)dropThing;
    gs[8]=(void*)startActor; gs[70]=(void*)getHero; gs[75]=(void*)bandits; gs[91]=(void*)spawn; gs[108]=(void*)removeThing;
    gs[371]=(void*)fixCamera; gs[370]=(void*)movie; gs[373]=(void*)fade; gs[376]=(void*)pause; gs[379]=(void*)pauseAll; gs[451]=(void*)giveTarget; thingSlots[6]=(void*)getPos;
    for (int a=0;a<5;++a) { actors[a].table=thingSlots; actors[a].id=a+1; }
    reinterpret_cast<float*>(def)[0xe68/4]=7.25f;
    reinterpret_cast<float*>(def)[0xe6c/4]=-9.5f;
    reinterpret_cast<float*>(def)[0xe70/4]=-22.0f;
    begin(5,1,0,0,false,false);
    check(run.regions==1 && run.frames==1 && run.lookups==0 && run.moralityCalls==0);
#ifndef FABLE_TEST_WITH_THREAD_OWNER
    begin(1,1,0,0,false,false);
    check(run.regions==1 && run.frames==0 && run.lookups==0);
    begin(2,3,0,0,false,false);
    check(run.regions==2 && run.frames==1 && run.lookups==2 && run.killedChecks==0 && run.baseDrops==2);
#endif
    for (int victim=1;victim<=2;++victim) {
        for (int living=0;living<=2;++living) {
            begin(2,50,victim,living,true,false);
            check(run.regions==3 && run.frames==1 && run.lookups==2);
            check(run.killedChecks==victim && run.livingChecks==(living==1?1:2));
            check(run.moralityCalls==1 && run.morality==(living?-9.5f:-22.0f));
            check(reinterpret_cast<unsigned char*>(script)[0x4f]==1 && run.baseDrops==2);
        }
    }
#ifndef FABLE_TEST_WITH_THREAD_OWNER
    begin(1,5,0,0,true,true);
    check(run.lookups==2 && run.killedChecks==2 && !run.moralityCalls && run.checks==5);
#endif
    begin(1,100,2,0,false,false);
    check(run.movie==1 && run.movieDrops==1 && !run.pauseFlag && run.fades==1 && run.pauses==1 && run.scenes==1 && run.removed==1);
    check(run.actorsStarted==1 && run.banditQueries==1 && run.createdLeader==1 && run.assignedLeader==1 && run.morality==-22.0f);
    check(reinterpret_cast<unsigned char*>(script)[0x4d]==1);
    begin(1,12,0,0,false,false);
    check(run.frames>=2 && run.killedChecks>=4 && !run.moralityCalls && !run.scenes && !reinterpret_cast<unsigned char*>(script)[0x4f]);
    banditCount=2;
    begin(1,100,1,2,false,false);
    check(assignedBandits==2 && run.assignedLeader==1 && run.createdLeader==1 && run.scenes==1 && !run.pauseFlag);
#ifndef FABLE_TEST_WITH_THREAD_OWNER
    const int fullChecks=run.checks;
    for(int limit=1;limit<=fullChecks;++limit) {
        begin(1,limit,1,2,false,false);
        check(run.checks==limit && run.createdLeader==0 && !run.pauseFlag);
    }
#endif
    for(int gate=0;gate<2;++gate) {
        begin(1,50,0,0,gate!=0,true);
        check(run.actorsStarted==3 && run.scenes==1 && run.movie==1 && run.movieDrops==1 && run.removed==1);
        check(run.morality==7.25f && run.moralityCalls==1 && cameras==2 && inserts==3 && !run.pauseFlag);
        check(reinterpret_cast<unsigned char*>(script)[0x4d]==1);
    }
    begin(1,50,1,0,false,true);
    check(run.scenes==1 && run.morality==7.25f && run.killedChecks==1 && !run.livingChecks);
    check(reinterpret_cast<unsigned char*>(script)[0x4f] && run.actorsStarted==3 && !run.pauseFlag);
    pGlobalScriptDef.Object=0;
    if (errors) { printf("00d0fe80_TEST FAIL %d\n",errors);return 1; }
    printf("00d0fe80_TEST PASS %d cases\n", cases); return 0;
}


inline const CCharString& CScriptThing::GetName() const { unobservedCall(); }
inline CCharString CScriptThing::GetDefName() const { unobservedCall(); }
inline CCharString CScriptThing::GetDataString() const { unobservedCall(); }
inline void CScriptThing::SetDataString(const CCharString&) { unobservedCall(); }
inline C3DVector CScriptThing::GetFocalPos() const { unobservedCall(); }
inline const C3DVector& CScriptThing::GetPos() const { unobservedCall(); }
inline C3DVector CScriptThing::GetHomePos() const { unobservedCall(); }
inline CCharString CScriptThing::GetCurrentMapName() const { unobservedCall(); }
inline CCharString CScriptThing::GetHomeMapName() const { unobservedCall(); }
inline float CScriptThing::GetAngleXY() const { unobservedCall(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CThing* CScriptThing::GetPThing() const { unobservedCall(); }
#endif
inline FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { unobservedCall(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { unobservedCall(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { unobservedCall(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsSneaking() const { unobservedCall(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsAwareOfHero() const { unobservedCall(); }
#endif
inline bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { unobservedCall(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CScriptThing CScriptThing::MsgWhoKilledMe() const { unobservedCall(); }
#endif
inline bool CScriptThing::MsgIsUsedBy(const CCharString&) const { unobservedCall(); }
inline bool CScriptThing::MsgIsHitBy(const CCharString&) const { unobservedCall(); }
inline bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { unobservedCall(); }
inline bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { unobservedCall(); }
inline bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { unobservedCall(); }
inline bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { unobservedCall(); }
inline CScriptThing CScriptThing::MsgWhoHitMe() const { unobservedCall(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString&) const { unobservedCall(); }
inline CScriptThing CScriptThing::MsgWhoTalkedToMe() const { unobservedCall(); }
inline bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { unobservedCall(); }
inline CScriptThing CScriptThing::MsgWhoExpressedToMe() const { unobservedCall(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline long CScriptThing::MsgHowLongWasExpressionPerformed() const { unobservedCall(); }
#endif
inline bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { unobservedCall(); }
inline CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { unobservedCall(); }
inline bool CScriptThing::MsgReceivedMoney(long&) const { unobservedCall(); }
inline bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { unobservedCall(); }
inline bool CScriptThing::MsgReceivedInventoryItem() const { unobservedCall(); }
inline bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { unobservedCall(); }
inline bool CScriptThing::MsgPerformedAnySpecialAbility() const { unobservedCall(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { unobservedCall(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { unobservedCall(); }
#endif
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString&) const { unobservedCall(); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString&) const { unobservedCall(); }
inline bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { unobservedCall(); }
inline bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { unobservedCall(); }
inline bool CScriptThing::MsgOpenedChest() const { unobservedCall(); }
inline bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { unobservedCall(); }
inline bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { unobservedCall(); }
inline bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { unobservedCall(); }
inline bool CScriptThing::MsgHitFriendWithRangedWeapon() const { unobservedCall(); }
inline bool CScriptThing::MsgHitEnemyWithBareHands() const { unobservedCall(); }
inline bool CScriptThing::MsgHitFriendWithBareHands() const { unobservedCall(); }
inline bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { unobservedCall(); }
inline bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { unobservedCall(); }
inline bool CScriptThing::MsgTalkedToAnyone() const { unobservedCall(); }
inline bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { unobservedCall(); }
inline bool CScriptThing::MsgPerformedFlourish() const { unobservedCall(); }
inline bool CScriptThing::MsgPerformedSuccessfulFlourish() const { unobservedCall(); }
inline bool CScriptThing::MsgOnMoralityChanged(long&) const { unobservedCall(); }
inline bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { unobservedCall(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKicked() const { unobservedCall(); }
#endif
inline bool CScriptThing::IsUnconscious() const { unobservedCall(); }
inline bool CScriptThing::IsUsable() const { unobservedCall(); }
inline bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { unobservedCall(); }
inline bool CScriptThing::IsOpenDoor() const { unobservedCall(); }
inline bool CScriptThing::IsSummonedCreature() const { unobservedCall(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline void CScriptThing::SetAsUsable(bool) { unobservedCall(); }
#endif
inline void CScriptThing::SetFriendsWithEverythingFlag(bool) { unobservedCall(); }
inline bool CScriptThing::GetActivationTriggerStatus() const { unobservedCall(); }
inline void CScriptThing::SetActivationTriggerStatus(bool) { unobservedCall(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline void CScriptThing::SetToKillOnLevelUnload(bool) { unobservedCall(); }
#endif
inline void CScriptThing::UpdateThingAttachment() { unobservedCall(); }
inline void CScriptThing::IncrementScriptCounter() { unobservedCall(); }
inline void CScriptThing::DecrementScriptCounter() { unobservedCall(); }
inline long CScriptThing::GetScriptCounter() { unobservedCall(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsDead() const { unobservedCall(); }
#endif
inline bool CScriptThing::IsNull() const { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector&, float, EScriptEntityMoveType, bool, bool) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::FollowThing(const CScriptThing&, float, bool) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { unobservedCall(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { unobservedCall(); }
inline CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, unsigned long, ETextGroupSelectionMethod, bool, bool, bool) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, const char*, ETextGroupSelectionMethod, bool, bool, bool) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing&, const CCharString&) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(const CCharString&, bool, bool, bool, bool, bool, bool, bool) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString&, bool, bool, bool, bool, bool, bool) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString&, long, bool, bool, bool, bool, bool, bool, bool) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing&, EScriptEntityMoveType, bool) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() { unobservedCall(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const { unobservedCall(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::Wait(float) { unobservedCall(); }
inline void CScriptGameResourceObjectScriptedThingBase::Validate() const { unobservedCall(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsEqualTo(const CScriptThing&) const { unobservedCall(); }
#endif
inline void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing&, const char*,
    const CCharString&, const CCharString&, const CCharString&, bool, bool) { unobservedCall(); }

typedef std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> CastMap;
typedef CCountedPointer<CScriptGameResourceObjectMovieBase> MoviePointer;
template CScriptGameResourceObjectScriptedThingBase& CastMap::operator[](const CCharString&);
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}
static void exerciseEmptyHandles()
{
    CCharString original("HERO");
    CCharString copy(original);
    check(!(original < copy) && !(copy < original));
    CScriptThing emptyThing;
    check(emptyThing.PImp.IsNull());
    // Exercise resource assignment on empty handles in the standalone fixture.
    CScriptGameResourceObjectBase left, right;
    left = right;
    check(!left.IntelligentPointer && !right.IntelligentPointer);
    MoviePointer movie;
    CastMap cast;
    check(cast.size()==0);
}
