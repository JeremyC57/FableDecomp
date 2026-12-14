#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include "engine/EHeroAbility.h"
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
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN
#include "engine/CQ_GuildTrainingScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_PHASE1_ARCHER_PASS26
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

typedef NScript::CQ_GuildTrainingScript Quest;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
typedef std::map<CCharString,Handle> Cast;
C3DVector CScriptThing::NullCoord;
namespace {
union Image { double align; unsigned char bytes[sizeof(Quest)]; } image;
Quest* owner=reinterpret_cast<Quest*>(image.bytes);
struct Game { void** v; };
void* slots[656];
Game game={slots};

typedef NScript::CQ_SunnyvaleMasterData Master;
union Saved {double align; unsigned char bytes[sizeof(Master)];} saved;
Master* master=reinterpret_cast<Master*>(saved.bytes);
int strings,handles,things,movies,frames,level,polls,cancel;
int starts,scene,camera,paused,castCount,assignments,warnings;
int damage,attack,collections,flags,protectedCount,attempts[2],delays;
int waiting,initial,releases,validity,lines,checks;
bool finished;
unsigned char thread[64];
CScriptThing* hero;
CScriptThing* animals;
Handle* actors[2];
void* actorSlots[79];
Game maze={actorSlots},player={actorSlots};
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

inline bool CCharString::operator!=(const char* value) const {return strcmp(text(*this),value)!=0;}
inline bool Handle::IsValid() const {return validity!=0;}
inline void Handle::Release() {++releases;}
inline void Handle::FollowThing(const CScriptThing&,float,bool) {abort();}
inline Handle& Handle::operator=(const Handle& rhs) {
    if(castCount) {assert(assignments<2 && &rhs==actors[1-assignments]); ++assignments;}
    return *this;
}
inline CScriptThing Handle::GetScriptThing() const {abort();}
inline void Handle::Speak(const CScriptThing&,const char*,ETextGroupSelectionMethod,bool,bool,bool) {abort();}
inline void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool) {abort();}
inline bool Handle::IsPerformingScriptTask() const {abort();}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating() {
    assert((void*)this==owner && ++polls<80);
    return polls==cancel || finished;
}
#endif
#ifndef FABLE_TEST_WITH_CAST
template<> inline Cast::map():_M_t(std::less<CCharString>(),std::allocator<Cast::value_type>()) {castCount=assignments=0;}
template<> inline Cast::~map() {}
#endif
template<> inline Handle& Cast::operator[](const CCharString& key) {

    assert(castCount<2 && !strcmp(text(key),castCount==0?"HERO":"MAZE"));
    ++castCount; return *actors[0];
}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString& name,Cast&,std::map<CCharString,bool>* b,std::map<CCharString,CCharString>* c,bool e,bool f) {
    assert(camera && paused && movies && !b && !c && !e && f && castCount==2 && assignments==2);
    assert(!strcmp(text(name),"CS_GUILD_BADHERO") && !scene++ && master->GuildWarningOccuring);
}
namespace {
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*) {assert(g==&game);return hero;}
void FABLE_FASTCALL step(Game* g,void*) {
    assert(g==&game && ++frames<12);
    thread[5]=frames==cancel;
    if(frames<=level) return;
    if(master->GuildWarningOccuring) {
        master->SkillTestOccuring=master->WillTestOccuring=false;
        return;
    }
    thread[5]=1;
    finished=true;
}
bool FABLE_FASTCALL loaded(Game* g,void*,const CCharString& name) {
    assert(g==&game && !strcmp(text(name),"HeroGuildComplex"));return frames>=level;
}
CScriptThing* FABLE_FASTCALL lookup(Game* g,void*,CScriptThing* out,const CCharString& name) {
    assert(g==&game && !strcmp(text(name),"PreMeleeMaze"));
    new(out) CScriptThing; out->PImp.Data=reinterpret_cast<CScriptThing*>(&maze);return out;
}
void FABLE_FASTCALL all(Game* g,void*,std::vector<CScriptThing>& list) {
    assert(g==&game && ++collections<=2 && !list.size());
    animals=(CScriptThing*)malloc(5*sizeof(CScriptThing));
    for(int i=0;i<5;++i) {
        new(animals+i) CScriptThing;
        actorSlots[0]=(*reinterpret_cast<void***>(animals+i))[0];
        *reinterpret_cast<void***>(animals+i)=actorSlots;
    }
    CScriptThing** p=reinterpret_cast<CScriptThing**>(&list);
    p[0]=animals;p[1]=p[2]=animals+5;
}
CCharString* FABLE_FASTCALL def(CScriptThing* t,void*,CCharString* out) {
    static const char* names[]={"CREATURE_BIRD_GUILD_SPARROW","CREATURE_RIVAL_HERO_WHISPER_APPRENTICE","CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE","CREATURE_RIVAL_HERO_MAZE","VILLAGER"};
    assert(t>=animals && t<animals+5);return new(out) CCharString(names[t-animals]);
}
void FABLE_FASTCALL friends(CScriptThing* t,void*,bool set) {assert(t==animals+4 && set);++flags;}
void FABLE_FASTCALL protect(Game* g,void*,const CScriptThing& t,bool a,bool b) {
    assert(g==&game && &t==animals+4 && !a && b && ++protectedCount==flags);
}
bool FABLE_FASTCALL fist(CScriptThing* t,void*) {assert(t==hero);++checks;return attack==1;}
bool FABLE_FASTCALL melee(CScriptThing* t,void*) {assert(t==hero);++checks;return attack==2;}
bool FABLE_FASTCALL ranged(CScriptThing* t,void*) {assert(t==hero);++checks;return attack==3;}
bool FABLE_FASTCALL direct(Game* g,void*,const CCharString& key) {assert(g==&maze && !strcmp(text(key),"SCRIPT_NAME_HERO"));return damage==1;}
bool FABLE_FASTCALL any(Game* g,void*,const CCharString& key) {assert(g==&maze && !strcmp(text(key),"SCRIPT_NAME_HERO"));return damage>=2;}
bool FABLE_FASTCALL special(Game* g,void*,EHeroAbility a,const CCharString& key) {
    assert(g==&maze && !strcmp(text(key),"SCRIPT_NAME_HERO") && a==HERO_ABILITY_HEAL_LIFE_SPELL);return damage==3;
}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing& t,Handle& h,EScriptAIPriority priority) {
    assert(g==&game && priority==SCRIPT_AI_PRIORITY_HIGHEST && master->GuildWarningOccuring && starts<2);
    assert((&t==hero)==(starts==1));
    if(attempts[starts]++<delays)return false;
    actors[starts++]=&h;return true;
}
long FABLE_FASTCALL conversation(Game* g,void*,const CScriptThing& who,bool x,bool y) {
    assert(g==&game && &who==hero && !x && !y && !warnings++);return 37;
}
void FABLE_FASTCALL line(Game* g,void*,long id,const CCharString& key,bool x,const CScriptThing& who,const CScriptThing& target) {
    static const char* linesByIndex[]={"TEXT_QST_028_GUILD_SEAL_FIRST_WARNING","TEXT_QST_028_GUILD_SEAL_SECOND_WARNING","TEXT_QST_028_GUILD_SEAL_THIRD_WARNING","TEXT_QST_028_GUILD_SEAL_FOURTH_WARNING"};
    assert(g==&game && id==37 && &who==hero && &target==hero && !x && !strcmp(text(key),linesByIndex[initial]) && !lines++);
}
void FABLE_FASTCALL wait(Game* g,void*,float seconds) {assert(g==&game && paused && lines && seconds==2);}
void FABLE_FASTCALL movie(Game* g,void*,const CCharString& name,Movie&) {assert(g==&game && !*text(name) && movies==1);}
void FABLE_FASTCALL pause(Game* g,void*,bool value) {assert(g==&game && paused!=int(value));paused=value;}
void FABLE_FASTCALL lockCamera(Game* g,void*,bool value) {assert(g==&game && paused && camera!=int(value));camera=value;}

int run(int at) {
    memset(&image,0,sizeof(image));memset(&saved,0,sizeof(saved));
    owner->Game=reinterpret_cast<CGameScriptInterfaceBase*>(&game);owner->MasterScriptData=master;
    owner->HeroWarnings=initial;master->SkillTestOccuring=(waiting&1)!=0;master->WillTestOccuring=(waiting&2)!=0;
    frames=polls=starts=scene=castCount=assignments=warnings=collections=flags=protectedCount=0;
    attempts[0]=attempts[1]=releases=lines=checks=0;
    *reinterpret_cast<void**>(image.bytes+0x2c)=thread;thread[5]=0;
    cancel=at;finished=false;
    owner->CheckFriendlyAttacks();
    assert(!strings && !handles && !things && !movies && !camera && !paused);
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    polls=frames;
#endif
    if(at) {assert(polls==at);return polls;}
    assert(finished && collections==1+level && protectedCount==collections && flags==collections);
    assert(checks==(attack?attack:3));
    bool trigger=attack && (damage==0 || damage==3);
    bool cut=trigger && initial==3 && !waiting;
    assert(owner->HeroWarnings==(trigger?(initial+1)%4:initial));
    assert(!master->GuildWarningOccuring && scene==int(cut) && starts==2*int(cut));
    assert(releases==starts*validity && lines==warnings && warnings==int(trigger && (initial!=3 || !waiting)));
    assert(frames==1+level+(cut?2*delays:int(trigger && initial==3 && waiting)));
    return polls;
}
}
template<class T> static void require(T ptr) {assert(ptr!=0);}
int main() {
    {
        CCharString textName("setup");assert(textName!="x");
        CScriptThing first,second;first=second;
        Handle a,b; a=b;
        Movie sample;
        Cast checkCast; require(&Cast::operator[]); require(&RunCutsceneMacro);
        require(&Handle::IsValid);require(&Handle::Release);
        require(&CScriptBase::IsActiveThreadTerminating);
    }
    slots[7]=(void*)step; slots[8]=(void*)start; slots[11]=(void*)loaded; slots[70]=(void*)getHero;
    slots[72]=(void*)lookup; slots[84]=(void*)all;slots[364]=(void*)conversation;slots[366]=(void*)line;
    slots[370]=(void*)movie;slots[371]=(void*)lockCamera;slots[376]=(void*)wait;slots[379]=(void*)pause;slots[517]=(void*)protect;
    actorSlots[2]=(void*)def;actorSlots[21]=(void*)direct;actorSlots[41]=(void*)special;actorSlots[42]=(void*)any;
    actorSlots[47]=(void*)melee;actorSlots[49]=(void*)ranged;actorSlots[51]=(void*)fist;actorSlots[67]=(void*)friends;
    hero=reinterpret_cast<CScriptThing*>(&player);
    int cases=0;
    for(int i=0;i<2048;++i) {
        attack=i&3;damage=(i>>2)&3;initial=(i>>4)&3;waiting=(i>>6)&3;level=(i>>8)&1;delays=(i>>9)&1;validity=(i>>10)&1;
        int n=run(0); ++cases;
        for(int j=1;j<=n;++j) {run(j);++cases;}
    }
    printf("00d45060_TEST PASS %d\n",cases);return 0;
}
