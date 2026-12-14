#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#include "fable_compiler.h"
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#ifdef FABLE_TEST_WITH_CAST
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#endif
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30

#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "engine/C3DVector.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_GhostGrannyNecklaceScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/EScriptAIPriority.h"
extern CGameScriptInterfaceBase* pDSTGame;
extern CDefPointer<const CScriptDef> pGlobalScriptDef;
CCharString __fastcall operator+(const CCharString& left, const char* right);   // 0x0099F600
#include "engine/fable_script_distance.h"
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString& talker) const { if (PImp.IsNull()) return false; return PImp->MsgIsTalkedToBy(talker); }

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

inline CCharString CScriptThing::GetDataString() const { abort(); }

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

typedef NScript::CV_GhostGrannyNecklaceScript Quest;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
typedef std::map<CCharString,Handle> Cast;
CDefPointer<const CScriptDef> pGlobalScriptDef;
C3DVector CScriptThing::NullCoord;
namespace {
union Image { double align; unsigned char bytes[sizeof(Quest)]; } image;
Quest* owner=reinterpret_cast<Quest*>(image.bytes);
union Def { double align; unsigned char bytes[sizeof(CScriptDef)]; } config;
CScriptDef* rules=reinterpret_cast<CScriptDef*>(config.bytes);
struct Game { void** v; };
void* slots[656];
Game game={slots};
unsigned char thread[64];
int strings,handles,things,movies,frames,know,level,retries,polls,cancel;
int summons,starts,flags,lookups,spoke,fx,waits,removed,award,scene,camera,attempts;
int paused,castCount,assignments,tests;
bool holding;
CScriptThing* hero;
Handle* speaker;
const char* text(const CCharString& s) {return *reinterpret_cast<const char* const*>(&s);}
}
inline CBaseClass::CBaseClass() {++things;}
inline CBaseClass::~CBaseClass() {assert(--things>=0);}
inline CBaseObject::CBaseObject():IntelligentPointer(0) {++handles;}
inline CBaseObject::~CBaseObject() {assert(--handles>=0);}
inline void CBaseObject::Validate() const {abort();}
inline bool CScriptThing::IsAlive() const {abort();}
inline CScriptThing::CScriptThing() {}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CScriptThing::~CScriptThing() {}
#endif
inline CScriptThing& CScriptThing::operator=(const CScriptThing&) {return *this;}
inline CCharString::CCharString(const char* value,long length):PStringData(0) {
    assert(length==-1); ++strings; *reinterpret_cast<const char**>(this)=value;
}
inline CCharString::~CCharString() {assert(--strings>=0);}
inline Movie::CScriptGameResourceObjectMovieBase() {assert(!movies++);}
inline Movie::~CScriptGameResourceObjectMovieBase() {assert(movies--==1 && !paused && !camera);}
inline bool Handle::IsValid() const {return false;}
inline void Handle::Release() {abort();}
inline void Handle::FollowThing(const CScriptThing&,float,bool) {abort();}
inline Handle& Handle::operator=(const Handle&) {++assignments;return *this;}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool) {abort();}
inline CScriptThing Handle::GetScriptThing() const {assert(speaker==this);return CScriptThing();}
inline void Handle::Speak(const CScriptThing& who,const char* what,ETextGroupSelectionMethod mode,bool a,bool b,bool c) {
    assert(this==speaker && &who==hero && !strcmp(what,"TEXT_QST_026_GHOST_GETTING_COLD"));
    assert(!mode && !a && b && !c && paused && !spoke++);
    waits=2;
}
inline bool Handle::IsPerformingScriptTask() const {assert(this==speaker);if(!waits)return false;--waits;return true;}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating() {
    assert((void*)this==owner && ++polls<100);
    return polls==cancel;
}
#endif
inline bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing&,const CScriptThing& target,float dist) {
    assert(&target==hero && dist==17);
    return (flags & (1<<(tests++%2)))!=0;
}
#ifndef FABLE_TEST_WITH_CAST
template<> inline Cast::map():_M_t(std::less<CCharString>(),std::allocator<Cast::value_type>()) {castCount=assignments=0;}
template<> inline Cast::~map() {}
#endif
template<> inline Handle& Cast::operator[](const CCharString& key) {
    assert(!strcmp(text(key),castCount==2?"GRAN":castCount==1?(owner->BanditKilled?"GRAN":"HERO"):owner->BanditKilled?"HERO":"BANDIT"));
    ++castCount; return *speaker;
}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString& name,Cast&,std::map<CCharString,bool>* b,std::map<CCharString,CCharString>* c,bool e,bool f) {
    assert(camera && paused && movies && !b && !c && !e && f && castCount==assignments);
    assert(castCount==(owner->BanditKilled?2:3));
    assert(!strcmp(text(name),owner->BanditKilled?"CS_GHOSTGRANNY_NECKLACE":"CS_GHOSTGRANNY_MURDERED"));++scene;castCount=assignments=0;
}
namespace {
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*) {assert(g==&game);return hero;}
bool FABLE_FASTCALL has(Game* g,void*,const CCharString& key,const CScriptThing& who) {
    assert(g==&game && !strcmp(text(key),"OBJECT_GHOST_GRANNY_NECKLACE") && &who==hero);
    return holding;
}
void FABLE_FASTCALL step(Game* g,void*) {
    assert(g==&game && ++frames<32);
    if(frames>=know) owner->HeroKnowsAboutNecklace=true;
    if(tests>=2) owner->BanditKilled=true;
    thread[5]=(frames==cancel);
}
bool FABLE_FASTCALL loaded(Game* g,void*,const CCharString& name) {
    assert(g==&game && !strcmp(text(name),"Greatwood_3"));return frames>=level;
}
CScriptThing* FABLE_FASTCALL lookup(Game* g,void*,CScriptThing* out,const CCharString& name) {
    static const char* keys[]={"M_GhostGrannyGettingColder","M_GhostGrannyMurderPoint","M_GhostGrannyGiveNecklace","M_HeroPointForGetNecklaceCS","GhostGrannyBandit"};
    assert(g==&game && lookups<5 && !strcmp(text(name),keys[lookups++]));return new(out) CScriptThing;
}
CScriptThing* FABLE_FASTCALL summon(Game* g,void*,CScriptThing* out,const CCharString& key,const C3DVector&,const CCharString& name,bool b) {
    assert(g==&game && !strcmp(text(key),"CREATURE_GHOST_VILLAGER_FEMALE") && !*text(name) && !b);
    ++summons; return new(out) CScriptThing;
}
CScriptThing* FABLE_FASTCALL nearby(Game* g,void*,CScriptThing* out,const CCharString& key,const C3DVector& pos,float radius,const CCharString& name,bool b) {
    assert(radius==9 && removed==1);return summon(g,0,out,key,pos,name,b);
}
void FABLE_FASTCALL disable(Game* g,void*,const CScriptThing&,bool b) {assert(g==&game && !b);}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing&,Handle& h,EScriptAIPriority priority) {
    assert(g==&game && priority==SCRIPT_AI_PRIORITY_HIGHEST);
    if(attempts++<retries) return false;
    if(!starts++) speaker=&h;
    return true;
}
void FABLE_FASTCALL removeActor(Game* g,void*,const CScriptThing&,bool a,bool b) {assert(g==&game && !a && b && !removed++);}
void FABLE_FASTCALL movie(Game* g,void*,const CCharString& name,Movie&) {assert(g==&game && !*text(name) && movies==1);}
void FABLE_FASTCALL pause(Game* g,void*,bool value) {assert(g==&game && paused!=int(value));paused=value;}
void FABLE_FASTCALL lockCamera(Game* g,void*,bool value) {assert(g==&game && paused && camera!=int(value));camera=value;}
void FABLE_FASTCALL give(Game* g,void*,const CCharString& key,long n,bool b) {
    assert(g==&game && !strcmp(text(key),"OBJECT_GHOST_GRANNY_NECKLACE") && n==-1 && !b && !award++ && !camera && paused);
}
CScriptThing* FABLE_FASTCALL effect(Game* g,void*,CScriptThing* out,const CCharString& key,const C3DVector&,const CCharString& name,float n,bool a,bool b) {
    assert(g==&game && !strcmp(text(key),"Ghost_Appear_01") && !*text(name) && !n && !a && !b && !fx++);return new(out) CScriptThing;
}
void FABLE_FASTCALL teleport(Game* g,void*,const CScriptThing&,const CScriptThing&,bool a) {assert(g==&game && !a && fx);}
float FABLE_FASTCALL health(Game* g,void*,const CScriptThing&) {assert(g==&game && paused);return (flags&4)?0.f:10.f;}
int one(int at) {
    memset(&image,0,sizeof(image)); owner->Game=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<void**>(image.bytes+0x2c)=thread;thread[5]=0;
    owner->HeroKnowsAboutNecklace=know==0;owner->BanditKilled=(flags&8)!=0;
    castCount=assignments=0;
    polls=frames=attempts=summons=starts=lookups=spoke=fx=waits=removed=award=scene=tests=0;
    cancel=at;
    owner->GhostGrannyHints();
    assert(!handles && !strings && !movies && !camera && !paused && things==1);
    if(holding) assert(!award && !lookups && !frames);
    else if(!at) {
        bool warn=(flags&9)==1,guide=(flags&10)==2;
        assert(owner->WarnedGettingCold==warn && owner->GuidedToBanditLocation==guide);
        assert(fx==int(warn) && spoke==int(warn && !(flags&4)) && scene==1+guide);
        assert(award==1 && removed==1 && summons==2 && starts==3+2*guide);
        assert(frames==(know>level?know:level)+retries+(!(flags&8))+2*spoke);
    } else assert(!award);
    return polls;
}
}
template<class T> static void require(T ptr) {assert(ptr!=0);}
int main() {
    {
        CCharString textName("setup");
        CScriptThing first,second;first=second;
        Handle a,b; a=b;
        Movie sample;
        Cast checkCast; require(&Cast::operator[]); require(&RunCutsceneMacro);
        require(&IsDistanceBetweenThingsUnder); require(&Handle::IsValid);require(&Handle::Release);
        require(&CScriptBase::IsActiveThreadTerminating);
    }
    slots[7]=(void*)step; slots[8]=(void*)start; slots[11]=(void*)loaded; slots[70]=(void*)getHero;
    slots[72]=(void*)lookup; slots[91]=(void*)summon; slots[92]=(void*)nearby; slots[100]=(void*)effect;
    slots[108]=(void*)removeActor; slots[121]=(void*)give; slots[184]=(void*)has; slots[264]=(void*)health;
    slots[370]=(void*)movie; slots[371]=(void*)lockCamera; slots[379]=(void*)pause; slots[469]=(void*)disable;
    slots[472]=(void*)teleport; slots[511]=(void*)disable; slots[591]=(void*)disable;
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=rules;
    rules->GGN_GhostSpawnDistance=17;rules->GGN_GhostSpawnNearby=9;
    CScriptThing actor;hero=&actor;
    int cases=0;
    for(flags=0;flags<16;++flags) for(know=0;know<3;++know)
    for(level=0;level<4;++level) for(retries=0;retries<3;++retries) {
        holding=true;one(0);holding=false;
        int count=one(0); cases+=2;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
        count=frames;
#endif
        for(int i=1;i<=count;++i) {one(i);++cases;}
    }
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=0;
    printf("00e8d2d0_TEST PASS %d hints and necklace paths\n",cases);
    return 0;
}
