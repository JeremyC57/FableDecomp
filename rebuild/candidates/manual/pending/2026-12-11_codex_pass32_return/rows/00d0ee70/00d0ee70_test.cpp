#ifndef FABLE_TEST_LINK_SUBJECT
#include "00d0ee70.cpp"
#else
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
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::~CScriptThing() { }
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0, called inside the expanded speech_movie dtor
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


#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
bool CScriptThing::IsEqualTo(const CScriptThing &) const { abort(); }
bool CScriptThing::IsSneaking() const { abort(); }
bool CScriptThing::IsSummonedCreature() const { abort(); }
bool CScriptThing::IsUnconscious() const { abort(); }
bool CScriptThing::IsUsable() const { abort(); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
bool CScriptThing::MsgIsKicked() const { abort(); }
bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
bool CScriptThing::MsgOpenedChest() const { abort(); }
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedFlourish() const { abort(); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
void CScriptThing::SetAsUsable(bool) { abort(); }
void CScriptThing::SetDataString(const CCharString&) { abort(); }
void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
void CScriptThing::UpdateThingAttachment() { abort(); }
void CScriptThing::DecrementScriptCounter() { abort(); }
bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
float CScriptThing::GetAngleXY() const { abort(); }
CCharString CScriptThing::GetCurrentMapName() const { abort(); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
CCharString CScriptThing::GetDefName() const { abort(); }
C3DVector CScriptThing::GetFocalPos() const { abort(); }
CCharString CScriptThing::GetHomeMapName() const { abort(); }
C3DVector CScriptThing::GetHomePos() const { abort(); }
const CCharString& CScriptThing::GetName() const { abort(); }
CThing* CScriptThing::GetPThing() const { abort(); }
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
long CScriptThing::GetScriptCounter() { abort(); }
void CScriptThing::IncrementScriptCounter() { abort(); }
bool CScriptThing::IsAwareOfHero() const { abort(); }
bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
bool CScriptThing::IsDead() const { abort(); }
bool CScriptThing::IsNull() const { abort(); }
bool CScriptThing::IsAlive() const { abort(); }
CCharString CScriptThing::GetDataString() const { abort(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }


static int failures, tests;
static void check(bool ok) { if (!ok) ++failures; }
static const char* str(const CCharString& s) { return *(const char* const*)&s; }
CCharString::CCharString(const char* txt,long len) { check(len==-1); *(const char**)this=txt; }
CCharString::~CCharString() {}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
CScriptThing::CScriptThing() {}
#ifndef FABLE_TEST_LINK_SUBJECT
CScriptGameResourceObjectScriptedThingBase::~CScriptGameResourceObjectScriptedThingBase() {}
template<> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer() {
    if (Info && --Info->RefCount == 0) {
        Info->DeleteFunc(Info->Data);
        delete Info;
    }
    Data = 0;
    Info = 0;
}
template<> unsigned long* std::vector<unsigned long>::erase(unsigned long* first,unsigned long* last) {
    check(first==_M_start && last==_M_finish); _M_finish=first;return first;
}
#endif
typedef std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> Cast;
#ifndef FABLE_TEST_LINK_SUBJECT
template<> Cast::map() : _M_t(std::less<CCharString>(),std::allocator<Cast::value_type>()) {}
typedef std::_Rb_tree<CCharString,Cast::value_type,std::_Select1st<Cast::value_type>,std::less<CCharString>,std::allocator<Cast::value_type> > CastTree;
template<> CastTree::~_Rb_tree() { clear(); }
template<> void CastTree::_M_erase(std::_Rb_tree_node<Cast::value_type>*) { abort(); }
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
bool CScriptBase::IsActiveThreadTerminating() {check(this==(CScriptBase*)questData); ++checks; return frame>=stopFrame || (stopCheck && checks>=stopCheck);}
bool CScriptThing::IsOpenDoor() const {check(tag(*this)==1);++gateQueries;return frame>=gatedAt;}
const C3DVector& CScriptThing::GetPos() const {check(tag(*this)==3);return leaderPos;}
template<class T> struct Vec : std::vector<T> {
    void replace(int n) {
        if (this->_M_start) {for(T* i=this->_M_start;i!=this->_M_finish;++i)i->~T(); free(this->_M_start);}
        this->_M_start=n?(T*)malloc(n*sizeof(T)):0;
        this->_M_finish=n?this->_M_start+n:this->_M_start;this->_M_end_of_storage._M_data=this->_M_finish;
        for(T* i=this->_M_start;i!=this->_M_finish;++i)new(i) T();
    }
};
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long>& dest) const {
    unsigned int id=tag(*this);check(id==5 || (id>=10 && id<12) || (id>=20 && id<22));
    check(frame>=loadedAt && frame>=gatedAt && dest.size()==0);if(firstKillFrame<0)firstKillFrame=frame;
    ++queried;int n=perFrame&(id==5?1:id<20?2:4);n=n?1:0;static_cast<Vec<unsigned long>&>(dest).replace(n);return n!=0;
}
static void __fastcall step(void*,void*) {++frame;check(frame<16);}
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
void __fastcall RunCutsceneMacro(const CCharString& nm,Cast&,std::map<CCharString,bool>* a,std::map<CCharString,CCharString>* b,bool c,bool e) { check(!strcmp(str(nm),"CS_BANDITCAMP_ALARM_OUTER")&&!a&&!b&&!c&&e&&movieStage==5);++cutscene;movieStage=6; }
static void __fastcall removeThing(void*,void*,const CScriptThing& t,bool a,bool b) {check(tag(t)==2&&!a&&b&&movieStage==6);movieStage=7;}
static CScriptThing* __fastcall create(void*,void*,CScriptThing* out,const CCharString& type,const C3DVector& pos,const CCharString& nm,bool flag) {
    check(!strcmp(str(type),"CREATURE_BANDIT_LEADER_LEVEL2")&&&pos==&leaderPos&&!*str(nm)&&!flag&&banditsTargeted==banditCount);new(out) CScriptThing();setTag(*out,4);++created;return out;
}
static void __fastcall target(void*,void*,const CScriptThing& t,const CScriptThing& h) {check(&h==&hero);if(tag(t)==4)++leaderTargeted;else {check(tag(t)==30u+banditsTargeted);++banditsTargeted;}}
int main() {
    slots[7]=(void*)step;slots[8]=(void*)script;slots[11]=(void*)loaded;slots[70]=(void*)getHero;slots[72]=(void*)lookup;slots[75]=(void*)bandits;slots[91]=(void*)create;slots[108]=(void*)removeThing;
    slots[231]=(void*)followers;slots[232]=(void*)summoned;slots[370]=(void*)movie;slots[373]=(void*)fade;slots[376]=(void*)pause;slots[379]=(void*)pauseEntities;slots[451]=(void*)target;
    setTag(hero,5);*(CScriptDef**)&pGlobalScriptDef=(CScriptDef*)defData;
    for(gatedAt=0;gatedAt<=2;gatedAt+=2)for(loadedAt=0;loadedAt<=3;loadedAt+=3)for(perFrame=0;perFrame<8;++perFrame)
    for(followerCount=0;followerCount<=2;followerCount+=2)for(summonCount=0;summonCount<=2;summonCount+=2)for(banditCount=0;banditCount<=2;banditCount+=2)
    for(int q=0;q<3;++q)for(stopCheck=0;stopCheck<30;++stopCheck) {
        memset(questData,0,sizeof(questData));questData[0x40/4]=(unsigned long)&slotPointer;stopFrame=7;frame=checks=movieStage=queried=gateQueries=0;firstKillFrame=-1;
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
    *(CScriptDef**)&pGlobalScriptDef=0;printf("00D0EE70_TEST %s %d (%d failures)\n",failures?"FAIL":"PASS",tests,failures);return failures!=0;
}

void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector&, float, EScriptEntityMoveType, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FollowThing(const CScriptThing&, float, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { abort(); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, unsigned long, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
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
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const { abort(); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Wait(float) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Validate() const { abort(); }
