#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#include "stlport/fable_containers.h"
#include "fable_string.h"
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "engine/CCountedPointer.h"
#ifdef FABLE_TEST_WITH_THREAD_OWNER
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CSpawnedFuncBase.h"
static union { double align; unsigned char bytes[sizeof(CSpawnedFuncBase)]; } threadState;
static CSpawnedFuncBase* active = reinterpret_cast<CSpawnedFuncBase*>(threadState.bytes);
#endif
#include "engine/CScriptThing.h"
inline CScriptThing::~CScriptThing() { }
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CRGBColour.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#ifdef _MSC_VER
template <> __declspec(noinline) inline std::vector<unsigned long>::vector(const std::allocator<unsigned long>& a)
    : std::_Vector_base<unsigned long, std::allocator<unsigned long> >(a) {}
#endif
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "stlport/fable_map.h"
template <> std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::map();    // 0x00CDBF70: this TU calls the ctor COMDAT
template <> std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::~map();   // 0x00CDBFB0: and the dtor COMDAT
#include "engine/CQ_BanditCampBossBattleScript.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_def_global.h"

#include "engine/TRetVoid.h"


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
inline bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsEqualTo(const CScriptThing &) const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsSneaking() const { abort(); }
#endif
inline bool CScriptThing::IsSummonedCreature() const { abort(); }
inline bool CScriptThing::IsUnconscious() const { abort(); }
inline bool CScriptThing::IsUsable() const { abort(); }
inline bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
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
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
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
inline void CScriptThing::DecrementScriptCounter() { abort(); }
inline bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
inline float CScriptThing::GetAngleXY() const { abort(); }
inline CCharString CScriptThing::GetCurrentMapName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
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
inline bool CScriptThing::IsAlive() const { abort(); }
inline CCharString CScriptThing::GetDataString() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
#endif


static int failures, tests;
static void check(bool ok) { if (!ok) ++failures; }
static const char* str(const CCharString& s) { return *(const char* const*)&s; }
inline CCharString::CCharString(const char* txt,long len) { check(len==-1); *(const char**)this=txt; }
inline CCharString::~CCharString() {}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseObject::CBaseObject() : IntelligentPointer(0) {}
inline CBaseObject::~CBaseObject() {}
inline void CBaseObject::Validate() const {}
inline CScriptThing::CScriptThing() {}
#ifndef FABLE_TEST_WITH_VECTOR_OWNERS
template<> unsigned long* std::vector<unsigned long>::erase(unsigned long* first,unsigned long* last) {
    check(first==_M_start && last==_M_finish); _M_finish=first;return first;
}
#endif
typedef std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> Cast;
#ifndef FABLE_TEST_WITH_CAST
template<> Cast::map() : _M_t(std::less<CCharString>(),std::allocator<Cast::value_type>()) {}
typedef std::_Rb_tree<CCharString,Cast::value_type,std::_Select1st<Cast::value_type>,std::less<CCharString>,std::allocator<Cast::value_type> > CastTree;
template<> CastTree::~_Rb_tree() { clear(); }
template<> inline void CastTree::_M_erase(std::_Rb_tree_node<Cast::value_type>*) { abort(); }
template<> Cast::~map() {}

#endif
static unsigned long questData[sizeof(NScript::CQ_BanditCampBossBattleScript)/4+1], defData[sizeof(CScriptDef)/4+1];
CDefPointer<const CScriptDef> pGlobalScriptDef;
static void* slots[452]; static void** slotPointer=slots;
static CScriptThing hero;
static C3DVector leaderPos;
static unsigned long tag(const CScriptThing& thing) {return ((const unsigned long*)&thing)[1];}
static void setTag(CScriptThing& thing,unsigned long t) {((unsigned long*)&thing)[1]=t;}
static int frame,gatedAt,loadedAt,stopFrame,stopCheck,checks,banditCount,perFrame,cutscene,movieStage,banditsTargeted,leaderTargeted,created,queried;
static int followerCount,summonCount,firstKillFrame,gateQueries;
#ifndef FABLE_TEST_WITH_THREAD_OWNER
bool CScriptBase::IsActiveThreadTerminating() {check(this==(CScriptBase*)questData); ++checks; return frame>=stopFrame || (stopCheck && checks>=stopCheck);}
#endif
inline bool CScriptThing::IsOpenDoor() const {check(tag(*this)==1);++gateQueries;return frame>=gatedAt;}
inline const C3DVector& CScriptThing::GetPos() const {check(tag(*this)==3);return leaderPos;}
template<class T> struct Vec : std::vector<T> {
    void replace(int n) {
        if (this->_M_start) {for(T* i=this->_M_start;i!=this->_M_finish;++i)i->~T(); free(this->_M_start);}
        this->_M_start=n?(T*)malloc(n*sizeof(T)):0;
        this->_M_finish=n?this->_M_start+n:this->_M_start;this->_M_end_of_storage._M_data=this->_M_finish;
        for(T* i=this->_M_start;i!=this->_M_finish;++i)new(i) T();
    }
};
inline bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long>& dest) const {
    unsigned int id=tag(*this);check(id==5 || (id>=10 && id<12) || (id>=20 && id<22));
    check(frame>=loadedAt && frame>=gatedAt && dest.size()==0);if(firstKillFrame<0)firstKillFrame=frame;
    ++queried;int n=perFrame&(id==5?1:id<20?2:4);n=n?1:0;static_cast<Vec<unsigned long>&>(dest).replace(n);return n!=0;
}
static void __fastcall step(void*,void*) {++frame;check(frame<16);
#ifdef FABLE_TEST_WITH_THREAD_OWNER
    active->StopRunning = frame >= stopFrame;
#endif
}
static bool __fastcall loaded(void*,void*,const CCharString& name) {check(!strcmp(str(name),"BanditCampMain"));return frame>=loadedAt;}
static CScriptThing* __fastcall lookup(void*,void*,CScriptThing* dest,const CCharString& name) {
    new(dest) CScriptThing();const char* nm=str(name);
    if(!strcmp(nm,"Gate1"))setTag(*dest,1);else if(!strcmp(nm,"Gate2Guard1"))setTag(*dest,2);
    else {check(!strcmp(nm,"DefensiveGuardLeader"));setTag(*dest,3);}return dest;
}
static CScriptThing& __fastcall getHero(void*,void*) {return hero;}
static void things(std::vector<CScriptThing>& vec,int n,int start) {Vec<CScriptThing>& v=static_cast<Vec<CScriptThing>&>(vec);v.replace(n);for(int i=0;i<n;++i)setTag(v[i],start+i);}
static bool __fastcall followers(void*,void*,const CScriptThing& whom,std::vector<CScriptThing>& v) {check(&whom==&hero);things(v,followerCount,10);return true;}
static bool __fastcall summoned(void*,void*,std::vector<CScriptThing>& v) {things(v,summonCount,20);return true;}
static long __fastcall bandits(void*,void*,const CCharString& nm,std::vector<CScriptThing>& v) {
    check(!strcmp(str(nm),"DefensiveGuardBandit") && movieStage==8);things(v,banditCount,30);return banditCount;
}
struct ResourceProbe {
    unsigned count;
    int released;
    int releaseStage;
    void* expected;
    CCPPointerInfo* shared;
    void reset(unsigned refCount, int stage) {
        count = refCount; released = 0; releaseStage = stage; expected = 0; shared = 0;
    }
    void finish(bool started) {
        check(released == (started && count == 1 ? 1 : 0));
        if (started && count == 2) {
            check(shared && shared->RefCount == 1);
            delete shared;
        }
    }
};
static ResourceProbe movieResource, entityResource;
static void __fastcall movieReleased(void* value) {
    check(value == movieResource.expected && movieStage == movieResource.releaseStage);
    ++movieResource.released;
}
static void __fastcall entityReleased(void* value) {
    check(value == entityResource.expected && movieStage == entityResource.releaseStage);
    ++entityResource.released;
}
template<class Handle>
static void attachResource(Handle& handle, ResourceProbe& state, void (__fastcall *release)(void*)) {
    check(handle.PImp.Data == 0 && handle.PImp.Info == 0);
    if (state.count) {
        state.expected = &handle;
        handle.PImp.Data = &handle;
        handle.PImp.Info = new CCPPointerInfo(state.count, release, &handle);
        if (state.count == 2) state.shared = handle.PImp.Info;
    }
}
static void __fastcall movie(void*,void*,const CCharString& nm,CScriptGameResourceObjectMovieBase& handle) {
    check(!*str(nm) && movieStage==0);
    attachResource(handle, movieResource, movieReleased);
    movieStage=1;
}
static void __fastcall pauseEntities(void*,void*,bool pause) {check(movieStage==(pause?1:7));movieStage=pause?2:8;}
static bool __fastcall script(void*,void*,const CScriptThing& t,CScriptGameResourceObjectScriptedThingBase& handle,EScriptAIPriority p) {check(&t==&hero&&(int)p==4&&movieStage==2);attachResource(handle, entityResource, entityReleased);movieStage=3;return true;}
static bool __fastcall fade(void*,void*,float first,float second,CRGBColour colour) {check(movieStage==3&&first==.5f&&second==.5f&&*(unsigned long*)&colour==0xff000000);movieStage=4;return true;}
static void __fastcall pause(void*,void*,float t){check(movieStage==4&&t==1.0f);movieStage=5;}
inline void __fastcall RunCutsceneMacro(const CCharString& nm,Cast&,std::map<CCharString,bool>* a,std::map<CCharString,CCharString>* b,bool c,bool e) { check(!strcmp(str(nm),"CS_BANDITCAMP_ALARM_OUTER")&&!a&&!b&&!c&&e&&movieStage==5);++cutscene;movieStage=6; }
static void __fastcall removeThing(void*,void*,const CScriptThing& t,bool a,bool b) {check(tag(t)==2&&!a&&b&&movieStage==6);movieStage=7;}
static CScriptThing* __fastcall create(void*,void*,CScriptThing* out,const CCharString& type,const C3DVector& pos,const CCharString& nm,bool flag) {
    check(!strcmp(str(type),"CREATURE_BANDIT_LEADER_LEVEL2")&&&pos==&leaderPos&&!*str(nm)&&!flag&&banditsTargeted==banditCount);new(out) CScriptThing();setTag(*out,4);++created;return out;
}
static void __fastcall target(void*,void*,const CScriptThing& t,const CScriptThing& h) {check(&h==&hero);if(tag(t)==4)++leaderTargeted;else {check(tag(t)==30u+banditsTargeted);++banditsTargeted;}}
#ifdef FABLE_TEST_WITH_THREAD_OWNER
static const int stopVariants = 1;
#else
static const int stopVariants = 30;
#endif
template<class T> static void checkFixture(T fn) { check(fn != 0); }
int main() {
    checkFixture(&RunCutsceneMacro);
    { CCharString gate("Gate1"); check(!strcmp(str(gate),"Gate1")); }
    { CScriptGameResourceObjectScriptedThingBase entity; check(entity.PImp.IsNull()); Cast cast; check(cast.begin()==cast.end()); }
    slots[7]=(void*)step;slots[8]=(void*)script;slots[11]=(void*)loaded;slots[70]=(void*)getHero;slots[72]=(void*)lookup;slots[75]=(void*)bandits;slots[91]=(void*)create;slots[108]=(void*)removeThing;
    slots[231]=(void*)followers;slots[232]=(void*)summoned;slots[370]=(void*)movie;slots[373]=(void*)fade;slots[376]=(void*)pause;slots[379]=(void*)pauseEntities;slots[451]=(void*)target;
    setTag(hero,5);*(CScriptDef**)&pGlobalScriptDef=(CScriptDef*)defData;
    for(gatedAt=0;gatedAt<=2;gatedAt+=2)for(loadedAt=0;loadedAt<=3;loadedAt+=3)for(perFrame=0;perFrame<8;++perFrame)
    for(followerCount=0;followerCount<=2;followerCount+=2)for(summonCount=0;summonCount<=2;summonCount+=2)for(banditCount=0;banditCount<=2;banditCount+=2)
    for(int q=0;q<3;++q)for(stopCheck=0;stopCheck<stopVariants;++stopCheck) {
        memset(questData,0,sizeof(questData));questData[0x40/4]=(unsigned long)&slotPointer;stopFrame=7;frame=checks=movieStage=queried=gateQueries=0;firstKillFrame=-1;
#ifdef FABLE_TEST_WITH_THREAD_OWNER
        active->StopRunning = false;
        reinterpret_cast<CScriptBase*>(questData)->PActiveThread = active;
#endif
        movieResource.reset((perFrame + stopCheck) % 3, 8);
        entityResource.reset((q + banditCount + stopCheck) % 3, 7);
        cutscene=banditsTargeted=leaderTargeted=created=0;float quota=q==2?4.5f:(float)q;((CScriptDef*)defData)->BAC_EnemiesToKillInFirstArea=quota;
        ((NScript::CQ_BanditCampBossBattleScript*)questData)->CheckForFirstAreaMassacre();bool gate=((unsigned char*)questData)[0x4c]!=0;
        check(gate==(cutscene==1));check((gate&&movieStage==8)||(!gate&&!movieStage));check(gateQueries>0);
        movieResource.finish(gate);
        entityResource.finish(gate);
        check(created==leaderTargeted);if(!stopCheck){int tick=gatedAt>loadedAt?gatedAt:loadedAt;
            int deaths=(perFrame&1?1:0)+(perFrame&2?followerCount:0)+(perFrame&4?summonCount:0);
            bool expected=quota<=(stopFrame-tick)*deaths;check(expected==gate&&leaderTargeted==(int)expected&&banditsTargeted==(expected?banditCount:0));check(firstKillFrame==tick);}
        ++tests;
    }
    *(CScriptDef**)&pGlobalScriptDef=0;printf("00d0ee70_TEST %s %d (%d failures)\n",failures?"FAIL":"PASS",tests,failures);return failures!=0;
}

inline void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector&, float, EScriptEntityMoveType, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::FollowThing(const CScriptThing&, float, bool) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { abort(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
inline CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, unsigned long, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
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
inline bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const { abort(); }
inline bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Wait(float) { abort(); }
inline void CScriptGameResourceObjectScriptedThingBase::Validate() const { abort(); }
