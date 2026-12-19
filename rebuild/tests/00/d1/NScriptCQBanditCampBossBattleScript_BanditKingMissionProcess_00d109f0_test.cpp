#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <new>
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_ENDGAME_HANDLE_ASSIGN_PASS32
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#ifdef FABLE_TEST_WITH_CAST
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#endif
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#define FABLE_RETAIL_SCRIPTED_HANDLE_ASSIGN_OWNER_PASS32
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
// Fixture-only novtable view. Production owns the CScriptThing table.
// The concrete return values below have their own virtual dispatch table.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_FIREHEART_VILLAGER_PASS33
#include "engine/CScriptThing.h"
#undef FABLE_TEST_FIREHEART_VILLAGER_PASS33
#undef FABLE_TEST_LINK_SUBJECT

class CScriptGameResourceObjectScriptedThingBase;
template<> CCountedPointer<CScriptGameResourceObjectScriptedThingBase>&
CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::operator=(
    const CCountedPointer<CScriptGameResourceObjectScriptedThingBase>&);
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CRGBColour.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"

#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "stlport/fable_map.h"

#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"
#include "engine/EHeroAbility.h"
#include "engine/EMusicSetType.h"
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CTimer.h"
#include "engine/TRetVoid.h"
#include "engine/CQ_BanditCampBossBattleScript.h"
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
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
inline CCharString CScriptThing::GetDataString() const { abort(); }
#endif

void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector&, float, EScriptEntityMoveType, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { abort(); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, const char*, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing&, const char*, const CCharString&, const CCharString&,
                                 const CCharString&, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing&, const CCharString&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(const CCharString&, bool, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString&, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString&, long, bool, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing&, EScriptEntityMoveType, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() { abort(); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Wait(float) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Validate() const { abort(); }

template CCountedPointer<CScriptThing>& CCountedPointer<CScriptThing>::operator=(
    const CCountedPointer<CScriptThing>&);

typedef NScript::CQ_BanditCampBossBattleScript Quest;
typedef NScript::CQ_SunnyvaleMasterData Master;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
typedef std::map<CCharString,Handle> Cast;
typedef std::vector<CScriptThing> Things;
CDefPointer<const CScriptDef> pGlobalScriptDef;
CGameScriptInterfaceBase* pDSTGame;
namespace {
struct FixtureThing : CScriptThing {};
typedef char FixtureThingFits[sizeof(FixtureThing) == sizeof(CScriptThing) ? 1 : -1];
template<class T> union Image {double align;unsigned char data[sizeof(T)];};
Image<Quest> image;
Quest* quest=reinterpret_cast<Quest*>(&image);
Image<Master> masterImage;
Master* master=reinterpret_cast<Master*>(&masterImage);
Image<CScriptDef> defImage;
CScriptDef* settings=reinterpret_cast<CScriptDef*>(&defImage);
struct Game{void** table;};
void* slots[704];
Game game={slots};
unsigned char thread[64];
CScriptThing* hero;
C3DVector pos;
Handle* entry;
int health,level,walls,killed,alive,ticks,frames,checks,stopAt,strings,objects,tests;
int actions,starts,released,pauses,camera,movies,scenes,casts,entries,shown,award,renown;
int removals,active,updates,bar,timer,open,faded,teleport,created,combat,autosave,avi;
float morality;
const char* text(const CCharString& s){return *reinterpret_cast<const char* const*>(&s);}
bool eq(const CCharString& s,const char* p){return !strcmp(text(s),p);}
}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
CBaseObject::CBaseObject():IntelligentPointer(0){++objects;}
CBaseObject::~CBaseObject(){assert(--objects>=0);}
void CBaseObject::Validate() const {abort();}
inline CBaseObject& CBaseObject::operator=(const CBaseObject& rhs){assert(this==entry && &rhs!=entry);++entries;return *this;}
inline bool CScriptThing::IsAlive() const {return alive!=0;}
inline const C3DVector& CScriptThing::GetPos() const {return pos;}
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CScriptThing::CScriptThing(const CScriptThing& other):CBaseClass(other),PImp(other.PImp){}
#endif
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
void Handle::Release(){assert(!released++ && timer);}
void Handle::FollowThing(const CScriptThing&,float,bool){abort();}
void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
bool Handle::IsPerformingScriptTask() const {abort();}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating(){assert(this==quest && ++checks<=64);return checks==stopAt;}
#endif
#ifndef FABLE_TEST_WITH_CAST
template<> inline Cast::~map(){}
#endif
template<> inline Handle& Cast::operator[](const CCharString& key){
    static const char* names[]={"HERO","HERO","KING","KING","HERO","SISTER","KING","HERO","SISTER"};
    assert(casts<9 && entries==casts && eq(key,names[casts]));++casts;return *entry;
}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString& name,Cast&,std::map<CCharString,bool>* b,std::map<CCharString,CCharString>* c,bool e,bool end){
    static const char* names[]={"CS_BANDITKING_INTRO_BLACK","CS_BANDITKING_INTRO","CS_BANDITKING_THERESA","CS_BANDITKING_THERESA_END"};
    assert(camera && pauses && !b && !c && !e && scenes<4 && eq(name,names[scenes]));
    assert(end==(scenes!=0) && entries==casts && casts==(scenes==0?1:3*scenes));++scenes;
}
namespace {
#define STUB(ret,name) ret FABLE_FASTCALL name
STUB(void,step)(Game* g,void*){assert(g==&game && ++frames<40);if(bar && health>0)health-=13;}
STUB(bool,loaded)(Game*,void*,const CCharString& k){
    if(eq(k,"BanditCampBoss"))return frames>=level;
    assert(eq(k,"BanditCampResidential"));return frames>=level+12;
}
STUB(CScriptThing*,getHero)(Game*,void*){return hero;}
STUB(CScriptThing*,lookup)(Game*,void*,CScriptThing* out,const CCharString& k){
    assert(eq(k,"BanditKingSpawn") || eq(k,"Gate3Inner"));return new(out) FixtureThing;
}
STUB(CScriptThing*,nearest)(Game*,void*,CScriptThing* out,const CScriptThing&,const CCharString& k){
    assert(eq(k,"CROWDBANDITS"));return new(out) FixtureThing;
}
STUB(CScriptThing*,creature)(Game*,void*,CScriptThing* out,const CCharString& k,const C3DVector& p,const CCharString& name,bool f){
    assert(&p==&pos && !f && eq(k,created?"CREATURE_SISTER":"CREATURE_BOSS_BANDIT_KING") && eq(name,created?"HeroSister":"BanditKing"));
    ++created;return new(out) FixtureThing;
}
STUB(bool,start)(Game*,void*,const CScriptThing&,Handle&,EScriptAIPriority priority){
    assert(priority==SCRIPT_AI_PRIORITY_HIGHEST);++starts;return true;
}
STUB(void,movie)(Game*,void*,const CCharString& name,Movie& handle){
    assert(eq(name,"") && !camera);
    assert(!handle.PImp.Data && !handle.PImp.Info);
    ++movies;
}
STUB(void,pauseAll)(Game*,void*,bool value){assert(pauses!=int(value));pauses=value;}
STUB(void,lockCamera)(Game*,void*,bool value){assert(pauses && camera!=int(value));camera=value;}
STUB(void,fadeFlag)(Game*,void*,bool b){assert(camera && scenes==int(!b));}
STUB(void,ability)(Game*,void*,EHeroAbility a,bool enabled){
    assert(enabled==(actions>=4) && a==((actions&1)?HERO_ABILITY_SUMMON_SPELL:HERO_ABILITY_GHOST_SWORD_SPELL));++actions;
}
STUB(void,cancel)(Game* g,void*,EHeroAbility a){assert(actions<2);ability(g,0,a,false);}
STUB(void,save)(Game*,void*){assert(actions==4 && !autosave++);}
STUB(void,tele)(Game*,void*,bool b){assert(teleport!=int(b));teleport=b;}
STUB(void,music)(Game*,void*,EMusicSetType m,bool a,bool b){assert(!a && !b && m==(active?MUSIC_SET_BOSS:MUSIC_SET_NULL));}
STUB(void,activate)(Game*,void*,const CCharString& k){assert(eq(k,"Q_BanditCamp_Barriers") && !active++);}
STUB(void,deactivate)(Game*,void*,const CCharString& k,unsigned long value){assert(active && eq(k,"Q_BanditCamp_Barriers") && !value);active=0;}
STUB(long,group)(Game*,void*,const CCharString& k,Things& v){
    assert(eq(k,"InvisibleWall") && v.empty());
    for(int i=0;i<walls;++i)v.push_back(FixtureThing());return walls;
}
STUB(void,hide)(Game*,void*,const CScriptThing&,bool value){assert(!value);++shown;}
STUB(void,usable)(Game*,void*,const CScriptThing&,bool value){assert(!value);}
STUB(void,killable)(Game*,void*,const CScriptThing&,bool a,bool b){assert(!a && b);}
STUB(void,face)(Game*,void*,const CScriptThing&,const CScriptThing& h,bool b){assert(!b && &h==hero);}
STUB(long,reg)(Game*,void*){assert(!timer++);return 17;}
STUB(void,dereg)(Game*,void*,long i){assert(i==17 && timer--==1);}
STUB(void,setTime)(Game*,void*,long i,long time){assert(timer && i==17 && time==5);}
STUB(long,timeLeft)(Game*,void*,long i){assert(timer && i==17);return ticks--;}
STUB(float,getHealth)(Game*,void*,const CScriptThing&){return float(health);}
STUB(void,display)(Game*,void*,bool b){assert(b==(active!=0));}
STUB(long,addBar)(Game*,void*,float value,float low,const CRGBColour&,const CRGBColour&,const CCharString& key,const CCharString& title,float scale){
    assert(!bar++ && released && value==health && low==0 && scale==1 && eq(key,"HUD_QUEST_ICON_TWINBLADE") && eq(title,""));return 61;
}
STUB(void,update)(Game*,void*,long id,float h,float a,float b){assert(bar && id==61 && h==health && a==-1 && b==-1);++updates;}
STUB(void,removeBar)(Game*,void*,long n){assert(bar--==1 && n==61);}
STUB(void,stopMusic)(Game*,void*,bool b){assert(!b && !bar);}
STUB(void,modify)(Game*,void*,const CScriptThing&,float diff,bool b){assert(!b && health+diff==25);health+=long(diff);}
STUB(void,video)(Game*,void*,const CCharString& name){assert(eq(name,"Data\\Video\\3_theresa_flashback_comp.xmv") && scenes==3);++avi;}
STUB(void,removeActor)(Game*,void*,const CScriptThing&,bool a,bool b){assert(!a && b);++removals;}
STUB(void,reset)(Game*,void*){assert(removals==2);++combat;}
STUB(void,experience)(Game*,void*,long amount){assert(combat);award=amount;}
STUB(void,pauseGame)(Game*,void*,float t){assert(t==0.2f);}
STUB(void,fade)(Game*,void*){++faded;}
STUB(void,openGate)(Game*,void*,const CScriptThing&){assert(faded);++open;}
STUB(void,points)(Game*,void*,long n){renown=n;}
STUB(void,moral)(Game*,void*,float f){morality=f;}
#undef STUB
int exercise(int delay,int stop){
    memset(&image,0,sizeof image);memset(&masterImage,0,sizeof masterImage);
    *reinterpret_cast<Game**>(image.data+0x40)=&game;
    *reinterpret_cast<Master**>(image.data+0x44)=master;
    *reinterpret_cast<void**>(image.data+0x2c)=thread;
    quest->TwinBladeKilled=killed!=0;
    ++tests;stopAt=stop;ticks=delay;health=101;teleport=1;
    frames=checks=actions=starts=released=pauses=camera=movies=scenes=casts=entries=shown=award=renown=0;
    removals=active=updates=bar=timer=open=faded=created=combat=autosave=avi=0;morality=0;
    quest->BanditKingMissionProcess();
    assert(objects==1 && !strings && !timer && !pauses && !camera);
    if(stop){assert(checks==stop && !quest->MissionSucceeded);return checks;}
    assert(quest->MissionSucceeded && actions==6 && open && teleport && !active && !bar && health==25 && updates==6);
    assert(quest->BanditKingFightStarted && quest->BanditKingFightEnded==(alive!=0) && quest->TheresaFrescoShown==(alive!=0));
    assert(master->BodyGuardsMustStandAndWait==!alive && quest->ItsAllOver==(alive!=0));
    assert(movies==1+alive && created==movies && starts==3*movies && scenes==2*movies && shown==walls);
    assert(award==alive*85 && avi==alive && renown==killed*31 && morality==(killed?-5.25f:10.5f));
    return checks;
}
template<class T> void require(T p){assert(p!=0);}
}
int main(){
    slots[7]=(void*)step;slots[8]=(void*)start;slots[11]=(void*)loaded;slots[70]=(void*)getHero;
    slots[72]=(void*)lookup;slots[75]=(void*)group;slots[77]=(void*)nearest;slots[87]=(void*)reg;
    slots[88]=(void*)dereg;slots[89]=(void*)setTime;slots[90]=(void*)timeLeft;slots[91]=(void*)creature;
    slots[108]=(void*)removeActor;slots[128]=(void*)experience;slots[151]=(void*)reset;slots[156]=(void*)moral;
    slots[161]=(void*)points;slots[264]=(void*)getHealth;slots[265]=(void*)modify;slots[276]=(void*)activate;
    slots[280]=(void*)deactivate;slots[321]=(void*)display;slots[324]=(void*)addBar;slots[332]=(void*)update;
    slots[338]=(void*)removeBar;slots[369]=(void*)video;slots[370]=(void*)movie;slots[371]=(void*)lockCamera;
    slots[374]=(void*)fade;slots[376]=(void*)pauseGame;slots[379]=(void*)pauseAll;slots[382]=(void*)fadeFlag;
    slots[398]=(void*)cancel;slots[399]=(void*)ability;slots[425]=(void*)openGate;slots[447]=(void*)usable;
    slots[475]=(void*)face;slots[511]=(void*)hide;slots[517]=(void*)killable;slots[565]=(void*)tele;
    slots[696]=(void*)music;slots[697]=(void*)stopMusic;slots[703]=(void*)save;
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=settings;
    settings->BAC_RenownAward=31.75f;settings->BAC_TheresaExperienceGift=85.5f;
    settings->BAC_TwinBladeKilledMorality=-5.25f;settings->BAC_TwinBladeSavedMorality=10.5f;
    require(&CScriptBase::IsActiveThreadTerminating);require(&Cast::operator[]);require(&RunCutsceneMacro);require(&Handle::Release);require(&Handle::operator=);
    {CCharString key("");Cast map;}
    FixtureThing star;hero=&star;Handle destination;entry=&destination;
    for(walls=0;walls<=6;++walls)for(alive=0;alive<2;++alive)for(killed=0;killed<2;++killed)
    for(level=0;level<4;++level)for(int delay=0;delay<4;++delay){
        int n=exercise(delay,0);
        for(int i=1;i<=n;++i)exercise(delay,i);
    }
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=0;
    printf("00d109f0_TEST PASS %d mission, cutscene and termination cases\n",tests);
    return 0;
}
