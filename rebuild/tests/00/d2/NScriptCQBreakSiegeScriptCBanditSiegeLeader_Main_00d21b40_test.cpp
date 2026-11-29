#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// 00d21b40 NScript::CQ_BreakSiegeScript::CBanditSiegeLeader::Main
// Leaf: ?Main@CBanditSiegeLeader@CQ_BreakSiegeScript@NScript@@EAEXXZ
// Flags: none
// Inline-budget: native 00411570 remains a call while the invoking equality and movie construction expand.
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRGBCOLOUR

#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0) { } else for
#endif
#include "fable_string.h"
#define FABLE_RETAIL_SIEGE_RESOURCE_SPECIALIZATIONS_PASS31
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#include "engine/CIsThingAlive.h"
#include "engine/CRGBColour.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CTimer.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_distance.h"
#include "engine/CSpawnedFunc2.h"
#include "engine/TRetVoid.h"


#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/fable_script_cutscene.h"
template std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::map();

template std::vector<CScriptThing>::~vector();
template std::vector<CScriptThing>::vector(const std::allocator<CScriptThing>&);
template std::_Vector_base<CScriptThing,std::allocator<CScriptThing> >::_Vector_base(const std::allocator<CScriptThing>&);
#define FABLE_RETAIL_BREAK_SIEGE_ORIGINAL_CTOR_PASS31
#define FABLE_RETAIL_SIEGE_LEADER_MAIN_PASS31
#include "engine/CQ_BreakSiegeScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
// Fidelity: scaffolding, not retail. The original entity binding uses this member.
namespace {
typedef NScript::CQ_BreakSiegeScript SiegeQuest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *SiegeAllocator)(
    SiegeQuest&, CScriptDataBase*, const CScriptThing&);
SiegeAllocator GetSiegeLeaderAllocator() { return &SiegeQuest::CBanditSiegeLeader::Alloc; }
}


#include "engine/C3DVector.h"
typedef NScript::CQ_BreakSiegeScript Quest;
typedef std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> Cast;
static Quest* quest;static CEntityScriptBase* owner;static CCountedPointer<CScriptThing> keys[12];
static int scenario,frame,checks,stop,route,tele,actors,freed,movies,mfreed,pauses,resumes,fixes,screens,scenes,guards,requested,removed,objective,enabled,matching,firstclaim,reclaim,releasecount,fades,attached,datas;
static bool valid,initiallyKnown,initiallyScreened,initiallyHit;static int hit;
#define CHECK(x) do {if(!(x)){fprintf(stderr,"scenario %d frame %d cancel %d checks %d line %d: %s\n",scenario,frame,stop,checks,__LINE__,#x);exit(2);}}while(0)
static bool eq(const CCharString& s,const char* n){return strcmp(s.GetAsCharArray(),n)==0;}
static int id(const CScriptThing& h){for(int i=0;i<12;++i)if(keys[i].Get()==h.PImp.Get())return i;abort();return -1;}
static CScriptThing thing(int i){CScriptThing h;h.PImp=keys[i];return h;}
class Actor: public CScriptGameResourceObjectScriptedThingBase {public:int number;Actor(int n):number(n){}~Actor(){++freed;}};
class Movie: public CScriptGameResourceObjectMovieBase {public:~Movie(){++mfreed;}};
const char CCharString::NullChar=0;
template<class T> void CBasicString<T>::SetString(const T* src,unsigned long n){
 PData=new T[n+1];memcpy(PData,src,n*sizeof(T));PData[n]=0;StringLength=n;DataLength=n+1;
}
CCharString::CCharString():PStringData(0) {}
CCharString::CCharString(const char* text,long len):PStringData(0){
 if(len<0)len=strlen(text);if(len)PStringData=new CCharStringData(text,len);
}
CCharString::CCharString(const CCharString& s):PStringData(s.PStringData){if(PStringData)++PStringData->NoRefs;}
CCharString::~CCharString(){if(PStringData && --PStringData->NoRefs==0)delete PStringData;}
const CCharString& CCharString::operator=(const CCharString& v){
 if(v.PStringData)++v.PStringData->NoRefs;
 if(PStringData && --PStringData->NoRefs==0)delete PStringData;
 PStringData=v.PStringData;return *this;
}

namespace std {
template<class K,class V,class KeyOfValue,class Compare,class A> _Rb_tree<K,V,KeyOfValue,Compare,A>::~_Rb_tree(){clear();}
template<class K,class V,class Compare,class A> map<K,V,Compare,A>::~map(){}
template<class K,class V,class Compare,class A> V& map<K,V,Compare,A>::operator[](const K& k) {
    iterator i=lower_bound(k);
    if(i==end() || key_comp()(k,(*i).first)) i=insert(i,value_type(k,V()));
    return (*i).second;
}
}
template<> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer(){ReleaseData();}

namespace std {
template<class K,class V,class KeyOfValue,class Compare,class A> void _Rb_tree<K,V,KeyOfValue,Compare,A>::_M_erase(_Rb_tree_node<V>* node){
    while(node){_M_erase(static_cast<_Rb_tree_node<V>*>(node->_M_right));_Rb_tree_node<V>* next=static_cast<_Rb_tree_node<V>*>(node->_M_left);_Destroy(&node->_M_value_field);this->_M_header.deallocate(node,1);node=next;}
}
template<> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base*,_Rb_tree_node_base*& root){root->_M_color=true;}
}
bool CCharString::operator<(const CCharString& other)const{return strcmp(GetAsCharArray(),other.GetAsCharArray())<0;}
CBaseObject::CBaseObject(const CBaseObject&){} CBaseObject& CBaseObject::operator=(const CBaseObject&){return *this;}

template<> CCountedPointer<CScriptGameResourceObjectScriptedThingBase>& CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::operator=(const CCountedPointer<CScriptGameResourceObjectScriptedThingBase>& v){
    ShareData(v.Data,v.Info);return *this;
}
class SiegeGame:public CGameScriptInterfaceBase {public:CScriptThing hero;
void NewScriptFrame() const{CHECK(++frame<20);quest->BanditSiegeStart=frame>=3;quest->StartSecondWave=frame>=5;quest->MissionSucceeded=frame>=8&&route!=4;quest->EndCutsceneDone=frame>=11;}
bool StartScriptingEntity(const CScriptThing& h,CScriptGameResourceObjectScriptedThingBase& r,EScriptAIPriority p){int n=id(h);CHECK(p==SCRIPT_AI_PRIORITY_HIGHEST&&r.PImp.IsNull());if(n==0){if(releasecount){++reclaim;if(route==2&&reclaim<3)return false;}else{++firstclaim;if(route==1&&firstclaim<3)return false;}}else{CHECK(n>=1&&n<=3);if(route==5)return false;}r.PImp.Reset(new Actor(n));++actors;return true;}
CScriptThing& GetHero(){return hero;}
float GetHealth(const CScriptThing& h) const{abort();}
long AddNewConversation(const CScriptThing& me,bool first,bool second) const{abort();}
void AddPersonToConversation(long id,const CScriptThing& h) const{abort();}
void AddLineToConversation(long id,const CCharString& n,bool force,const CScriptThing& speaker,const CScriptThing& listener) const{abort();}
long RegisterTimer(){abort();}
void SetTimer(long id,long time){abort();}
long GetTimer(long id) const{abort();}
void DeregisterTimer(long id){abort();}
void StartMovieSequence(const CCharString& n,CScriptGameResourceObjectMovieBase& m){CHECK(eq(n,"")&&m.PImp.IsNull()&&movies++==0);m.PImp.Reset(new Movie);}
void PauseAllNonScriptedEntities(bool v){if(v){CHECK(pauses++==0);}else{CHECK(pauses==1&&resumes++==0);}}
void SetQuestCardObjective(const CCharString& n,const CCharString& t,const CCharString& m,const CCharString& tag) const{CHECK(eq(n,"BreakSiege")&&eq(t,"TEXT_QUEST_BREAK_SIEGE_OBJECTIVE_02")&&eq(m,"KnotholeGlade")&&eq(tag,"KnotholeGlade")&&quest->HeroLetInTown&&objective++==0);}
void ClearThingHasInformation(const CScriptThing& h) const{abort();}
void GiveThingBestEnemyTarget(const CScriptThing& me,const CScriptThing& h) const{abort();}
void Error(const CCharString&, const CCharString&, const CCharString&, unsigned long) const{abort();}
void TraceMessage(const CCharString&) const{abort();}
void Validate() const{abort();}
void SetDebugCameraType(long) const{abort();}
void DeactivateBoastUi() const{abort();}
bool IsXbox() const{abort();}
bool IsEntityUnderScriptedControl(const CScriptThing&) const{abort();}
bool IsActiveThreadTerminating() const{abort();}
bool IsLevelLoaded(const CCharString&) const{abort();}
bool IsRegionLoaded(const CCharString&) const{abort();}
bool IsRegionLoadedAndPreloaded(const CCharString&) const{abort();}
bool IsRegionDefLoaded(const CCharString&) const{abort();}
const CCharString& GetRegionName() const{abort();}
bool MsgIsLevelLoaded(const CCharString&) const{abort();}
bool MsgIsLevelUnloaded(const CCharString&) const{abort();}
bool MsgOnLevelLoaded(std::list<CCharString,std::allocator<CCharString> >&) const{abort();}
bool MsgOnLevelUnloaded(std::list<CCharString,std::allocator<CCharString> >&) const{abort();}
bool MsgIsRegionLoaded(const CCharString&) const{abort();}
bool MsgIsRegionUnloaded(const CCharString&) const{abort();}
bool MsgOnRegionLoaded(CCharString&) const{abort();}
bool MsgOnRegionUnloaded(CCharString&) const{abort();}
bool MsgOnRegionPreunload(CCharString&) const{abort();}
bool MsgOnQuestCompleted(const CCharString&) const{abort();}
bool MsgOnAnyQuestCompleted(CCharString&) const{abort();}
bool MsgOnQuestFailed(const CCharString&) const{abort();}
bool MsgOnQuestCompletedBeforeScreenShown(const CCharString&) const{abort();}
bool MsgOnQuestFailedBeforeScreenShown(const CCharString&) const{abort();}
bool MsgOnQuestAccepted(CCharString&) const{abort();}
bool MsgOnFeatAccepted(long&) const{abort();}
bool MsgIsBoastMade(long) const{abort();}
bool MsgOnBoastMade(long&, CCharString&) const{abort();}
bool MsgOnBoastsMade(std::vector<std::pair<long,CCharString>,std::allocator<std::pair<long,CCharString> > >&) const{abort();}
void RemoveBoastMessage() const{abort();}
bool IsQuestStartScreenActive(CCharString&) const{abort();}
bool MsgOnLeavingQuestStartScreen(CCharString&) const{abort();}
bool MsgOnLeavingExperienceSpendingScreen() const{abort();}
long MsgIsQuestionAnsweredYesOrNo() const{abort();}
bool MsgIsGameInfoClickedPast() const{abort();}
bool MsgIsTutorialClickedPast() const{abort();}
bool MsgIsActionModeButtonPressed() const{abort();}
bool MsgOnExpressionPerformed(CCharString&) const{abort();}
bool MsgIsCutSceneSkipped() const{abort();}
void RemoveAllCutSceneSkippedMessages() const{abort();}
bool MsgOnHeroHairTypeChanged(EClothingCoversArea, CCharString&) const{abort();}
bool MsgOnHeroUsedTeleporter(CCharString&) const{abort();}
bool MsgOnHeroUsedGuildSeal() const{abort();}
bool MsgOnGameSavedManually() const{abort();}
bool MsgOnHeroSlept(bool&) const{abort();}
bool MsgOnHeroFiredRangedWeapon() const{abort();}
bool MsgOnHeroCastSpell(EHeroAbility&) const{abort();}
bool MsgOnHeroPickedPocket(CScriptThing&) const{abort();}
bool MsgOnHeroPickedLock(CScriptThing&) const{abort();}
bool MsgOnFishingGameFinished(CScriptThing&) const{abort();}
bool MsgOnTavernGameFinished(const CScriptThing&) const{abort();}
bool MsgOnHeroRewardedWithItemsFrom(CCharString&) const{abort();}
bool MsgOnChestOpeningCancelled() const{abort();}
void DontPopulateNextLoadedRegion() const{abort();}
void GetWanderingPopulationScriptDefNameInCurrentRegion(CCharString&) const{abort();}
void GetWanderingPopulationScriptDefNameInRegion(const CCharString&, CCharString&) const{abort();}
bool IsHeroAllowedHenchmenInCurrentRegion() const{abort();}
bool IsHeroAllowedHenchmenInRegion(const CCharString&) const{abort();}
void PostAddScriptedEntities() const{abort();}
bool IsPlayerHoldingUnsheatheRangedWeaponButton() const{abort();}
bool IsPlayerHoldingLockTargetButton() const{abort();}
bool IsPlayerHoldingFireRangedWeaponButton() const{abort();}
bool IsPlayerHoldingFirstPersonTargetingButton() const{abort();}
bool IsHeroInProjectileWeaponMode() const{abort();}
CScriptThing GetHeroTargetedThing() const{abort();}
CScriptThing GetThingWithScriptName(const CCharString&, const CCharString&) const{abort();}
CScriptThing GetThingWithScriptName(const CCharString& n) const{if(eq(n,"KG_ChiefBreakSiege"))return thing(2);if(eq(n,"KG_Sheriff"))return thing(3);CHECK(eq(n,"M_Blockage"));return thing(4);}
CScriptThing GetRandomThingWithScriptName(const CCharString&) const{abort();}
long GetAllThingsWithScriptName(const CCharString& n,std::vector<CScriptThing>& v) const{CHECK(eq(n,"TeleportPoint")&&v.size()==0);for(int i=0;i<tele;++i)v.push_back(thing(6+i));return tele;}
long GetAllCreaturesInAreaWithScriptName(const CCharString&, const C3DVector&, float, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const{abort();}
CScriptThing GetNearestWithScriptName(const CScriptThing&, const CCharString&) const{abort();}
CScriptThing GetFurthestWithScriptName(const CScriptThing&, const CCharString&) const{abort();}
long GetAllThingsWithDefNameByDistanceFrom(const CScriptThing&, const CCharString&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const{abort();}
long GetAllThingsWithDefName(const CCharString&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const{abort();}
CScriptThing GetNearestWithDefName(const CScriptThing&, const CCharString&) const{abort();}
CScriptThing GetFurthestWithDefName(const CScriptThing&, const CCharString&) const{abort();}
CScriptThing GetThingWithUID(unsigned __int64) const{abort();}
long GetAllCreaturesExcludingHero(std::vector<CScriptThing,std::allocator<CScriptThing> >&) const{abort();}
long GetAllThingsInLevel(const CCharString&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const{abort();}
bool IsThingWithThisUIDAlive(unsigned __int64) const{abort();}
CScriptThing CreateCreature(const CCharString&, const C3DVector&, const CCharString&, bool) const{abort();}
CScriptThing CreateCreatureNearby(const CCharString&, const C3DVector&, float, const CCharString&, bool) const{abort();}
CScriptThing CreateCreatureOnEntity(const CCharString&, const CScriptThing&, const CCharString&) const{abort();}
CScriptThing TurnCreatureInto(const CScriptThing&, const CCharString&) const{abort();}
void SetCreatureCreationDelayFrames(long){abort();}
void ResetCreatureCreationDelayFrames(){abort();}
CScriptThing CreateObject(const CCharString&, const C3DVector&, const CCharString&) const{abort();}
CScriptThing CreateObject(const CCharString&, const C3DVector&, float, const CCharString&) const{abort();}
CScriptThing CreateObjectOnEntity(const CCharString& n,const CScriptThing& h,const CCharString& tag) const{CHECK(eq(n,"OBJECT_BANDIT_PALISADES_01")&&id(h)==4&&eq(tag,"Blockage")&&guards==3);return thing(5);}
CScriptThing CreateEffect(const CCharString&, const CScriptThing&, const CCharString&, const CCharString&, bool, bool) const{abort();}
CScriptThing CreateEffect(const CCharString&, const C3DVector&, const CCharString&, float, bool, bool) const{abort();}
CScriptThing CreateLight(const C3DVector&, const CRGBColour&, const CCharString&, float, float, bool) const{abort();}
CScriptThing CreateExperienceOrb(const C3DVector&, long) const{abort();}
CScriptThing CreateExplosion(const CCharString&, const C3DVector&, const C3DVector*, CCharString) const{abort();}
CScriptThing CreatePhysicalBarrier(float, const C3DVector&, const C3DVector*, CCharString) const{abort();}
CScriptThing CreateRumble(const C3DVector&, float, float, CCharString) const{abort();}
void ClearAllRumbles() const{abort();}
void RemoveThing(const CScriptThing& h,bool a,bool b) const{CHECK(id(h)==0&&!a&&b&&frame>=11&&removed++==0);}
void ShowOnScreenMessage(const CCharString&, float) const{abort();}
void ShowOnScreenMessage(const CCharString&, const CCharString&, const CCharString&, float) const{abort();}
void ShowOnScreenMessage(const C2DVector&, const CCharString&, const CRGBColour&, const CCharString&) const{abort();}
void AddScreenMessage(const CCharString&, ETextGroupSelectionMethod) const{abort();}
void AddScreenTitleMessage(const CCharString&, float, bool) const{abort();}
void GiveHeroYesNoQuestion(const CCharString&, const CCharString&, const CCharString&, const CCharString&, bool) const{abort();}
void DisplayGameInfo(const CCharString&) const{abort();}
void DisplayGameInfoText(const CWideString&) const{abort();}
bool IsSafeToDisplayGameInfo() const{abort();}
bool DisplayTutorial(ETutorialCategory) const{abort();}
bool IsTutorialSystemEnabled() const{abort();}
void GiveHeroWeapon(const CCharString&, bool) const{abort();}
void GiveHeroObject(const CCharString&, long, bool) const{abort();}
void SetWeaponAsHerosActiveWeapon(const CCharString&) const{abort();}
void GiveHeroItem(const CScriptThing&) const{abort();}
bool GiveHeroItemsFromContainer(const CScriptThing&, bool) const{abort();}
void TakeObjectFromHero(const CCharString&) const{abort();}
void GiveHeroGold(long) const{abort();}
long GetHeroGold() const{abort();}
void GiveHeroExperience(long) const{abort();}
void SetHeroAbleToGainExperience(bool) const{abort();}
void SheatheHeroWeapons() const{abort();}
void SetHeroWillAsUsable(bool) const{abort();}
void SetHeroWeaponsAsUsable(bool) const{abort();}
void SetWeaponOutCrimeEnabled(bool) const{abort();}
void SetGuardsIgnoreCrimes(bool) const{abort();}
void RemoveAllHeroWeapons() const{abort();}
bool IsReportedOrUnreportedCrimeKnown(const CScriptThing&) const{abort();}
void ConfiscateAllHeroItems() const{abort();}
void ConfiscateAllHeroWeapons() const{abort();}
void ConfiscateItemsOfTypeFromHero(const CCharString&) const{abort();}
void ReturnAllConfiscatedItemsToHero() const{abort();}
bool GiveHeroTutorial(ETutorialCategory) const{abort();}
void MakeHeroCarryItemInHand(const CCharString&) const{abort();}
void MakeHeroCarryItemInHand(const CScriptThing&, bool, bool) const{abort();}
void AddTattooToHero(const CCharString&) const{abort();}
void GiveHeroAbility(EHeroAbility, bool) const{abort();}
bool IsPlayerZTargetingThing(const CScriptThing&) const{abort();}
bool IsPlayerCreatureBlocking() const{abort();}
bool IsPlayerCreatureReadyToFireProjectileWeapon(float&) const{abort();}
long GetPlayerCreatureCombatMultiplier() const{abort();}
long GetPlayerCreatureCombatMultiplierRunningNumHits() const{abort();}
void ResetPlayerCreatureCombatMultiplier() const{abort();}
bool IsPlayerCreatureFlourishEnabled() const{abort();}
void SetPlayerCreatureOnlyTarget(const CScriptThing&) const{abort();}
void ResetPlayerCreatureOnlyTarget() const{abort();}
void RespawnHero(bool) const{abort();}
void GiveHeroMorality(float) const{abort();}
float GetHeroMorality() const{abort();}
EMorality GetHeroMoralityCategory() const{abort();}
void ChangeHeroMoralityDueToTheft() const{abort();}
void ChangeHeroMoralityDueToPicklock() const{abort();}
void GiveHeroRenownPoints(long) const{abort();}
long GetHeroRenownLevel() const{abort();}
bool IsHeroRenownLevelFull() const{abort();}
void IncreaseHeroRenownLevel() const{abort();}
long GetHeroStrengthLevel() const{abort();}
long GetHeroSkillLevel() const{abort();}
long GetHeroWillLevel() const{abort();}
long GetHeroStatLevel(EHeroTrainableStatType) const{abort();}
long GetHeroStatMax(EHeroTrainableStatType) const{abort();}
void SetHeroAge(float) const{abort();}
float GetHeroAge() const{abort();}
void SetHeroAsTeenager(bool) const{abort();}
void SetHeroAsApprentice(bool) const{abort();}
float GetDistanceHeroCanBeHeardFrom() const{abort();}
long GetHeroRoughExperienceLevel() const{abort();}
long GetHeroExperienceAvailableToSpend() const{abort();}
float GetHeroFatness() const{abort();}
float GetHeroScariness() const{abort();}
float GetHeroAttractiveness() const{abort();}
float GetHeroWillEnergyLevel() const{abort();}
void SetHeroWillEnergyLevel(float) const{abort();}
void SetHeroWillEnergyAsAbleToRefill(bool) const{abort();}
long GetNumberOfItemsOfTypeInInventory(const CCharString&) const{abort();}
bool IsObjectInThingsPossession(const CCharString&, const CScriptThing&) const{abort();}
bool IsHeroHandLampLit() const{abort();}
void SetHeroHandLampAsLit(bool) const{abort();}
bool IsWearingClothingItem(const CScriptThing&, const CCharString&) const{abort();}
bool IsHeroNaked() const{abort();}
void RemoveHeroClothing() const{abort();}
void SetHeroAsWearing(const CCharString&) const{abort();}
void ChangeHeroHairstyle(const CCharString&) const{abort();}
void RemoveHeroHairstyle() const{abort();}
bool IsWearingHairstyle(CScriptThing&, const CCharString&) const{abort();}
bool IsPlayerCarryingItemOfType(const CCharString&) const{abort();}
bool IsPlayerWieldingWeapon() const{abort();}
bool IsEntityWieldingWeapon(const CScriptThing&) const{abort();}
bool IsEntityWieldingMeleeWeapon(const CScriptThing&) const{abort();}
bool IsEntityWieldingRangedWeapon(const CScriptThing&) const{abort();}
bool GetPreviouslyWieldedMeleeWeaponName(CCharString&) const{abort();}
bool GetPreviouslyWieldedRangedWeaponName(CCharString&) const{abort();}
bool IsEntityAbleToAttack(const CScriptThing&) const{abort();}
CScriptThing EntityGetThingInPrimarySlot(const CScriptThing&) const{abort();}
void ApplyHeroPenaltyForDeath() const{abort();}
void GiveHeroTitle(const CCharString&) const{abort();}
EHeroTitle GetHeroTitle() const{abort();}
void EntitySetAsMarryable(const CScriptThing&, bool) const{abort();}
void EntitySetAsAbleToRegionFollowWhenMarried(const CScriptThing&, bool) const{abort();}
void EntityForceMarriageToHero(const CScriptThing&, bool) const{abort();}
bool IsEntityMarriedToHero(const CScriptThing&) const{abort();}
bool IsEntityMarriable(const CScriptThing&) const{abort();}
bool GetHeroHasMarried() const{abort();}
bool GetHeroHasCurrentMarriage() const{abort();}
bool GetHeroHasDivorcedMarriage() const{abort();}
bool GetHeroHasChildren() const{abort();}
bool GetHeroHasMurderedWife() const{abort();}
bool IsHeroChild() const{abort();}
void CancelHeroTeleportEffects() const{abort();}
long GetNumberOfTimesHeroHasHadSex() const{abort();}
void SetNumberOfTimesHeroHasHadSex(long) const{abort();}
void SetHeroAsHavingHadSex(bool) const{abort();}
void SetHeroAsHavingHadGaySex(bool) const{abort();}
void GiveThingHeroRewardItem(const CScriptThing&, const CCharString&, const CCharString&) const{abort();}
void GiveThingItemInHand(const CScriptThing&, const CCharString&, bool) const{abort();}
void GiveThingItemInSlot(const CScriptThing&, const CCharString&, const CCharString&) const{abort();}
void GiveHeroExpression(const CCharString&, long, bool) const{abort();}
bool HeroHasExpression(const CCharString&) const{abort();}
bool IsHeroPerformingExpression(const CCharString&) const{abort();}
bool IsDPadButtonHeldForExpression(const CCharString&) const{abort();}
void EntityFollowThing(const CScriptThing&, const CScriptThing&, float, bool) const{abort();}
void EntityStopFollowing(const CScriptThing&) const{abort();}
bool GetFollowingEntityList(const CScriptThing&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const{abort();}
bool GetHeroSummonedCreaturesList(std::vector<CScriptThing,std::allocator<CScriptThing> >&) const{abort();}
bool GetPerceivingHeroEntityList(std::vector<CScriptThing,std::allocator<CScriptThing> >&) const{abort();}
bool IsEntityFollowingHero(const CScriptThing&) const{abort();}
void EntitySetAsAllowedToFollowHero(const CScriptThing&, bool) const{abort();}
void EntitySetAsAllowedToChangeRegionFollowingState(const CScriptThing&, bool) const{abort();}
void EntitySetAsRespondingToFollowAndWaitExpressions(const CScriptThing&, bool) const{abort();}
void EntitySetAsMirroringHeroEnemyRelationsWhileFollowing(const CScriptThing&, bool) const{abort();}
void TeleportAllFollowersToHeroPosition() const{abort();}
void EntityTeleportToHeroPosition(const CScriptThing&) const{abort();}
void SendEntityEvent(NEntityEvents::EEventType, const CScriptThing&, const CScriptThing&, CThing*) const{abort();}
float GetWaterHeightAtPosition(const C3DVector&) const{abort();}
bool IsFishingSpotEnabled(const CScriptThing&) const{abort();}
void DisableFishingSpot(const CScriptThing&) const{abort();}
void UpdateFishWeight(const CScriptThing&) const{abort();}
float GetBestFishWeight(const CCharString&) const{abort();}
void HeroGoFishing(bool) const{abort();}
long GetHeroFishingLevel() const{abort();}
void HeroGoDigging() const{abort();}
void HeroStopDigging() const{abort();}
void HeroPlayOracleMinigame() const{abort();}
bool IsHeroPlayingOracleMinigame() const{abort();}
bool HasHeroWonOracleMinigame() const{abort();}
void HeroPlayFireheartMinigame() const{abort();}
void HeroQuitFireheartMinigame() const{abort();}
bool HasHeroForceQuitFireheartMinigame() const{abort();}
float GetHeroHealth() const{abort();}
float GetHeroHealthMax() const{abort();}
float GetHeroHealthPercentage() const{abort();}
long GetHeroWillEnergy() const{abort();}
long GetHeroWillEnergyMax() const{abort();}
long GetHeroWillEnergyPercentage() const{abort();}
void ChangeHeroHealthBy(float, bool, bool) const{abort();}
void ModifyThingHealth(const CScriptThing&, float, bool) const{abort();}
void EntitySetMaxHealth(const CScriptThing&, float, bool) const{abort();}
void SetThingAsKilled(const CScriptThing&) const{abort();}
void GiveHeroNewQuestObjective(const CCharString&, unsigned long) const{abort();}
void TellHeroQuestObjectiveCompleted(unsigned long) const{abort();}
void TellHeroQuestObjectiveFailed(unsigned long) const{abort();}
void AddQuestRegion(const CCharString&, const CCharString&) const{abort();}
void SetQuestWorldMapOffset(const CCharString&, const C2DCoordI&) const{abort();}
bool IsHeroOnQuest() const{abort();}
void HeroReceiveMessageFromGuildMaster(const CCharString&, const CCharString&, bool, bool) const{abort();}
void SetGuildMasterMessages(bool) const{abort();}
void ActivateQuest(const CCharString&) const{abort();}
void ActivateMultipleQuests(const CArray<CCharString>&) const{abort();}
void ActivateQuestWithoutLoadingResources(const CCharString&) const{abort();}
void ActivateMultipleQuestsWithoutLoadingResources(const CArray<CCharString>&) const{abort();}
void DeactivateQuest(const CCharString&, unsigned long) const{abort();}
void DeactivateQuestLater(const CCharString&, unsigned long) const{abort();}
void PrepareQuestsWhenFinalQuestIsActivated(const CCharString&) const{abort();}
void PrepareQuestsWhenFinalQuestIsCompleted() const{abort();}
bool IsQuestActive(const CCharString&) const{abort();}
bool IsQuestRegistered(const CCharString&) const{abort();}
bool IsQuestCompleted(const CCharString&) const{abort();}
bool IsQuestFailed(const CCharString&) const{abort();}
void SetQuestAsCompleted(const CCharString&, bool, bool, bool) const{abort();}
void SetQuestAsFailed(const CCharString&, bool, const CWideString&, bool) const{abort();}
void SetQuestAsPersistent(const CCharString&, bool) const{abort();}
const CCharString& GetExclusiveQuestScriptName() const{abort();}
void AddQuestCard(const CCharString&, const CCharString&, bool, bool) const{abort();}
void RemoveQuestCardFromGuild(const CCharString&) const{abort();}
void RemoveQuestCardFromHero(const CCharString&) const{abort();}
void GiveHeroQuestCardDirectly(const CCharString&, const CCharString&, bool) const{abort();}
void SetQuestCardGoldReward(const CCharString&, long) const{abort();}
void SetQuestCardRenownReward(const CCharString&, long) const{abort();}
void RemoveAllAvailableQuestCardsFromGuild() const{abort();}
void FailAllActiveQuests() const{abort();}
void GetAllActiveQuestInfo(std::vector<CCharString,std::allocator<CCharString> >&, std::vector<CCharString,std::allocator<CCharString> >&) const{abort();}
void AddFeatCard(long, const CCharString&, const CCharString&) const{abort();}
void AddBoast(const CCharString&, long, long, long, bool, const CCharString&, long) const{abort();}
void RemoveBoast(long, const CCharString&) const{abort();}
void SetBoastAsFailed(long, const CCharString&) const{abort();}
void SetBoastAsCompleted(long, const CCharString&) const{abort();}
bool IsBoastTaken(long, const CCharString&) const{abort();}
void AddLogBookEntry(const CWideString&, const CWideString&, const CWideString&, long) const{abort();}
void KickOffQuestStartScreen(const CCharString& n,bool a,bool b) const{CHECK(eq(n,"BreakSiege")&&a&&!b&&!quest->QuestStartScreened&&screens++==0);}
void KickOffDeathScreen() const{abort();}
void KickOffCreditsScreen(CCharString&) const{abort();}
void SetPreferredQuickAccessItem(const CCharString&, long, long) const{abort();}
CCharString GetDeathRecoveryMarkerName() const{abort();}
void SetDeathRecoveryMarkerName(const CCharString&) const{abort();}
void ResetDeathRecoveryMarkerNameToDefault() const{abort();}
bool IsToFailQuestOnDeath() const{abort();}
void SetWhetherToFailQuestOnDeath(bool) const{abort();}
void ResetWhetherToFailQuestOnDeathToDefault() const{abort();}
CScriptThing GetMostRecentValidUsedTarget() const{abort();}
CCharString GetMostRecentValidUsedTargetName() const{abort();}
void DisplayQuestInfo(bool) const{abort();}
void SetQuestInfoName(const char*) const{abort();}
void SetQuestInfoText(const char*) const{abort();}
long AddQuestInfoBar(float, float, const CRGBColour&, const CRGBColour&, const CCharString&, const CCharString&, float) const{abort();}
long AddQuestInfoBarHealth(const CScriptThing&, const CRGBColour&, const CCharString&, float) const{abort();}
long AddQuestInfoTimer(const CTimer&, const CCharString&, float) const{abort();}
long AddQuestInfoCounter(const CCounter&, const CCharString&, float) const{abort();}
long AddQuestInfoCounter(const CCharString&, long, float) const{abort();}
long AddQuestInfoCounterList(const CCharString&, long, float) const{abort();}
long AddQuestInfoTick(const CCharString&, bool, float) const{abort();}
long AddQuestInfoTick(EGameAction, bool, float) const{abort();}
void UpdateQuestInfoBar(long, float, float, float) const{abort();}
void ChangeQuestInfoBarColour(long, const CRGBColour&, const CRGBColour&) const{abort();}
void UpdateQuestInfoTimer(long, float) const{abort();}
void UpdateQuestInfoCounter(long, long, long) const{abort();}
void UpdateQuestInfoCounterList(long, long, long) const{abort();}
void UpdateQuestInfoTick(long, bool) const{abort();}
void RemoveQuestInfoElement(long) const{abort();}
void RemoveAllQuestInfoElements() const{abort();}
void DisplayTime(bool) const{abort();}
void DisplayMoneyBag(bool) const{abort();}
void DisplayMiniGameInfo(bool, EMiniGameType) const{abort();}
void UpdateMiniGameInfoBar(float) const{abort();}
bool IsEntityPickPocketable(const CScriptThing&) const{abort();}
bool IsEntityPickLockable(const CScriptThing&) const{abort();}
bool IsEntityStealable(const CScriptThing&) const{abort();}
void EntitySetAsPickPocketed(const CScriptThing&) const{abort();}
void EntitySetAsPickLocked(const CScriptThing&) const{abort();}
void EntitySetAsStolen(const CScriptThing&) const{abort();}
void MiniMapAddMarker(const CScriptThing&, const CCharString&) const{abort();}
void MiniMapSetMarkerGraphic(const CScriptThing&, const CCharString&) const{abort();}
void MiniMapRemoveMarker(const CScriptThing&) const{abort();}
void MiniMapRemoveAllMarkers() const{abort();}
void MiniMapAllowRouteBetweenRegions(const CCharString&, const CCharString&, bool) const{abort();}
void MiniMapSetAsEnabled(bool) const{abort();}
void EntitySetAsHiddenOnMiniMap(const CScriptThing&, bool) const{abort();}
void SetHUDEnabled(bool) const{abort();}
bool TextEntryExists(const CCharString&) const{abort();}
CCharString GetValidTextEntryNameWithAttitude(const CScriptThing&, const CCharString&) const{abort();}
void SetThingHasInformation(const CScriptThing&, bool, bool, bool) const{abort();}
void EntitySetWillBeUsingNarrator(const CScriptThing&, const CCharString&) const{abort();}
void EntityResetAsPureAINarrator(const CScriptThing&) const{abort();}
void RemoveConversation(long, bool) const{abort();}
bool IsConversationActive(long) const{abort();}
void PlayAVIMovie(const CCharString&) const{abort();}
void FixMovieSequenceCamera(bool v) const{CHECK(v==(fixes==0)&&fixes<2);++fixes;}
void FadeScreenOutUntilNextCallToFadeScreenIn(float x,float y){CHECK(x==0.5f&&y==0.0f&&fades++==0);}
bool FadeScreenOut(float, float, CRGBColour){abort();}
void FadeScreenIn(){abort();}
bool IsScreenFadingOut() const{abort();}
void Pause(float) const{abort();}
void EndCutFade(){abort();}
void EndLetterBox(){abort();}
void PauseAllEntities(bool){abort();}
void SetAllowScreenFadingOnNextRegionChange(bool){abort();}
void SetAllowScreenFadingIfAlreadyFaded(bool){abort();}
void SetToKeepHeroAbilitiesDuringCutscenes(bool) const{abort();}
void SetToDisplayTutorialsDuringCutscenes(bool) const{abort();}
void SetCutsceneMode(bool, bool) const{abort();}
bool IsInCutscene() const{abort();}
void SetCutsceneSkippable(bool) const{abort();}
void SetCutsceneSkippableWhilePaused(bool) const{abort();}
void SetCutsceneActionMode(bool, const CCharString&) const{abort();}
void PreloadNewScene(float) const{abort();}
void StartProgressDisplay() const{abort();}
void StopProgressDisplay() const{abort();}
void SetScreenMessagesEnabled(bool) const{abort();}
bool IsHeroControlledByPlayer() const{abort();}
bool IsInMovieSequence() const{abort();}
void CancelAbilitiesForCutscene() const{abort();}
void ResumeAbilitiesForCutscene() const{abort();}
void CancelUsingAbility(EHeroAbility) const{abort();}
void SetAbilityAvailability(EHeroAbility, bool) const{abort();}
void SetEnvironmentalEffectsAlwaysUpdate(bool) const{abort();}
void SetDeadCreaturesAndExperienceOrbsAndDropBagsAsHidden(bool) const{abort();}
void RemoveDeadCreature(const CCharString&) const{abort();}
void CameraSetCameraPreloadFlag(bool) const{abort();}
void CameraCircleAroundThing(const CScriptThing&, const C3DVector&, float) const{abort();}
void CameraCircleAroundPos(const C3DVector&, const C3DVector&, float) const{abort();}
void CameraMoveToPosAndLookAtPos(const C3DVector&, const C3DVector&, float) const{abort();}
void CameraMoveToPosAndLookAtThing(const C3DVector&, const CScriptThing&, float) const{abort();}
void CameraMoveBetweenLookingAt(const C3DVector&, const C3DVector&, const C3DVector&, float, float) const{abort();}
void CameraMoveBetweenLookingAt(const C3DVector&, const C3DVector&, const CScriptThing&, float, float) const{abort();}
void CameraMoveBetweenLookFromAndLookTo(const C3DVector&, const C3DVector&, const C3DVector&, const C3DVector&, float) const{abort();}
void CameraUseCameraPoint(const CCharString&, const CScriptThing&, float, long, long) const{abort();}
void CameraUseCameraPoint(const CScriptThing&, const CScriptThing&, float, long, long) const{abort();}
void CameraUseCameraPoint(const CCharString&, const C3DVector*, const CRightHandedSet*, float, long, long) const{abort();}
void CameraUseCameraPoint(const CScriptThing&, const C3DVector*, const CRightHandedSet*, float, long, long) const{abort();}
void CameraDoConversation(const CScriptThing&, const CScriptThing&, ECameraOp, bool) const{abort();}
void CameraDefault(){abort();}
void CameraResetToViewBehindHero(float){abort();}
bool IsCameraInScriptedMode() const{abort();}
void CameraUseScreenEffect(float, float, float) const{abort();}
void CameraCancelScreenEffect() const{abort();}
bool IsCameraPosOnScreen(const C3DVector&) const{abort();}
float GetGameAngleXY() const{abort();}
void CameraEarthquakeIntensityAtPos(const C3DVector&, float, float) const{abort();}
void CameraShake(float, float) const{abort();}
void OpenDoor(const CScriptThing&) const{abort();}
void CloseDoor(const CScriptThing&) const{abort();}
void OpenHouseDoors(const CScriptThing&) const{abort();}
void CloseHouseDoors(const CScriptThing&) const{abort();}
void JamDoor(const CScriptThing&) const{abort();}
void SetDoorTriggerType(const CScriptThing&, EDoorTriggerType) const{abort();}
void OverrideAutomaticHouseLocking(const CScriptThing&, bool) const{abort();}
void SetHouseOwnedByPlayer(const CScriptThing&, bool, bool) const{abort();}
void SetBuyableHouseAsScripted(const CScriptThing&, bool) const{abort();}
bool IsChestOpen(const CScriptThing&) const{abort();}
bool OpenChest(const CScriptThing&, bool) const{abort();}
void CloseChest(const CScriptThing&) const{abort();}
long GetNumberOfKeysNeededToUnlockChest(const CScriptThing&, CCharString&) const{abort();}
void DisplayLockedChestMessage(const CScriptThing&) const{abort();}
void SetTrophyAsMountable(const CScriptThing&, bool) const{abort();}
void SetVillageLimbo(const CScriptThing&, bool) const{abort();}
void SetCreatureNotReload(const CScriptThing&) const{abort();}
bool IsSleepingTime(const CScriptThing&) const{abort();}
void EnableGuards(const CScriptThing&, bool) const{abort();}
void EnableVillagerDefTypes(const CScriptThing&, bool, const CCharString&) const{abort();}
CScriptThing TryToRespawnDefNamed(const CScriptThing&, const CCharString&, const C3DVector&) const{abort();}
void ClearHeroEnemyOfGuards(const CScriptThing&) const{abort();}
void SetThingAsUsable(const CScriptThing&, bool) const{abort();}
void SetThingHomeBuilding(const CScriptThing&, const CScriptThing&) const{abort();}
void SetVillageAttitude(const CScriptThing&, EScriptVillageAttitude) const{abort();}
void AddCrimeCommitted(const CScriptThing&, ECrime, bool, const CScriptThing*, const CScriptThing*, EOpinionPostDeedType) const{abort();}
void ClearThingBestEnemyTarget(const CScriptThing&) const{abort();}
void EntitySetInLimbo(const CScriptThing&, bool, bool) const{abort();}
bool IsEntityInLimbo(const CScriptThing&) const{abort();}
bool EntityGetShotStrikePos(const CScriptThing&, C3DVector&) const{abort();}
void EntitySetNegateAllHits(const CScriptThing&, bool) const{abort();}
void EntitySetEvadeAllHits(const CScriptThing&, bool) const{abort();}
void EntitySetAbleToBeEngagedInCombat(const CScriptThing&, bool) const{abort();}
void EntitySetAlwaysBlockAttacksFromThing(const CScriptThing&, const CScriptThing&, bool) const{abort();}
void EntitySetAttackThingImmediately(const CScriptThing&, const CScriptThing&, bool, bool) const{abort();}
void EntitySetCombatType(const CScriptThing&, const CCharString&) const{abort();}
void EntityResetCombatTypeToDefault(const CScriptThing&) const{abort();}
void EntitySetMaxNumberOfAttackers(const CScriptThing&, long) const{abort();}
void EntityClearMaxNumberOfAttackers(const CScriptThing&) const{abort();}
void EntityAttachToScript(const CScriptThing& h,const CCharString& n) const{CHECK(id(h)==5&&eq(n,"BreakSiege")&&attached++==0);}
void EntitySetCombatAbility(const CScriptThing&, float) const{abort();}
void EntitySetRangedTarget(const CScriptThing&, const CScriptThing&) const{abort();}
void EntityClearRangedTarget(const CScriptThing&) const{abort();}
void EntitySetTargetable(const CScriptThing&, bool) const{abort();}
void EntitySetTargetingType(const CScriptThing&, ETargetingType) const{abort();}
void EntitySetTargetingValidTargetWithoutLOS(const CScriptThing&, bool) const{abort();}
void EntityTeleportToThing(const CScriptThing&, const CScriptThing&, bool) const{abort();}
void EntityTeleportToPosition(const CScriptThing&, const C3DVector&, float, bool, bool) const{abort();}
void EntitySetFacingAngle(const CScriptThing&, float, bool) const{abort();}
void EntitySetFacingAngleTowardsThing(const CScriptThing&, const CScriptThing&, bool) const{abort();}
void EntitySetPerceptionVariables(const CScriptThing&, float, float, float) const{abort();}
void SetThingPersistent(const CScriptThing&, bool) const{abort();}
void EntitySetThingAsWantingMoney(const CScriptThing&, long) const{abort();}
void EntitySetAppearanceMorphSeed(const CScriptThing&, long) const{abort();}
void SetEntityAsRegionFollowing(const CScriptThing&, const CScriptThing&, bool) const{abort();}
void SetEntityAsFollowingHeroThroughTeleporters(const CScriptThing&, bool) const{abort();}
void EntitySetAppearanceSeed(const CScriptThing&, unsigned long) const{abort();}
void EntityGetAppearanceSeed(const CScriptThing&, unsigned long&) const{abort();}
void EntitySetAsForSale(const CScriptThing&, bool) const{abort();}
void EntitySetStockItemPrice(const CScriptThing&, long) const{abort();}
long EntityGetStockItemPrice(const CScriptThing&) const{abort();}
void EntityPlayObjectAnimation(const CScriptThing&, const CCharString&, bool) const{abort();}
void EntitySetMaxRunningSpeed(const CScriptThing&, float) const{abort();}
void EntitySetMaxWalkingSpeed(const CScriptThing&, float) const{abort();}
void EntityResetMaxRunningSpeed(const CScriptThing&) const{abort();}
void EntityResetMaxWalkingSpeed(const CScriptThing&) const{abort();}
void EntityAttachToVillage(const CScriptThing&, const CScriptThing&) const{abort();}
void EntitySetAsSittingOnFloor(const CScriptThing&, bool) const{abort();}
void EntitySetAsHavingBoundHands(CScriptThing&, bool) const{abort();}
void EntitySetAsRemoveAllMovementBlockingModes(CScriptThing&) const{abort();}
void EntitySetAsScared(const CScriptThing&, bool) const{abort();}
void EntitySetAsDrunk(CScriptThing&, bool) const{abort();}
void EntityForceToLookAtThing(const CScriptThing&, const CScriptThing&) const{abort();}
void EntityForceToLookAtCamera(const CScriptThing&, bool) const{abort();}
void EntityForceToLookAtNothing(const CScriptThing&) const{abort();}
void EntityResetForceToLookAt(const CScriptThing&) const{abort();}
void EntitySetShotAccuracyPercentage(const CScriptThing&, long) const{abort();}
CScriptThing EntityGetStandingOnThing(const CScriptThing&) const{abort();}
CScriptThing EntityGetStandingInsideBuilding(const CScriptThing&) const{abort();}
void EntityDropGenericBox(const CScriptThing&) const{abort();}
void EntitySheatheWeapons(const CScriptThing&, bool) const{abort();}
void EntityUnsheatheWeapons(const CScriptThing&, bool) const{abort();}
void EntityUnsheatheMeleeWeapon(const CScriptThing&, bool) const{abort();}
void EntityUnsheatheRangedWeapon(const CScriptThing&, bool) const{abort();}
void EntitySetAlpha(const CScriptThing&, float, bool) const{abort();}
void EntitySetAsDrawable(const CScriptThing&, bool) const{abort();}
void EntitySetCutsceneBehaviour(const CScriptThing&, ECutsceneBehaviour) const{abort();}
ESex EntityGetSex(const CScriptThing&) const{abort();}
void EntitySetAsAbleToWalkThroughSolidObjects(const CScriptThing&, bool) const{abort();}
void EntitySetAsRespondToHit(const CScriptThing&, bool) const{abort();}
void EntitySetAsDamageable(const CScriptThing&, bool) const{abort();}
void EntitySetAsKillable(const CScriptThing&, bool, bool) const{abort();}
void EntitySetAsLocked(const CScriptThing&, bool) const{abort();}
void EntityDecapitate(const CScriptThing&) const{abort();}
void EntityGiveGold(const CScriptThing&, long) const{abort();}
void EntitySetAllowBossPhaseChanges(const CScriptThing&, bool) const{abort();}
long EntityGetBossPhase(const CScriptThing&) const{abort();}
void EntitySetBossPhase(const CScriptThing&, long) const{abort();}
void EntityResetCreatureMode(const CScriptThing&) const{abort();}
bool EntitySetAsReceivingEvents(const CScriptThing&, bool) const{abort();}
void EntitySetAsToAddToComboMultiplierWhenHit(const CScriptThing&, bool) const{abort();}
void EntitySetAsToAddToStatChangesWhenHit(const CScriptThing&, bool) const{abort();}
void EntityLeaveCombatStance(const CScriptThing&) const{abort();}
void EntitySetAsUseMovementInActions(const CScriptThing&, bool) const{abort();}
void EntitySetAsDisplayingEmoteIcon(const CScriptThing&, bool) const{abort();}
void EntitySetAsCollidableToThings(const CScriptThing&, bool) const{abort();}
void EntityEnableGravity(const CScriptThing&, bool) const{abort();}
void EntitySetLightAsOn(const CScriptThing&, bool) const{abort();}
void EntityFadeOut(const CScriptThing&, float) const{abort();}
void EntityFadeIn(const CScriptThing&, float) const{abort();}
void EntityBeginLoadingAnimation(const CScriptThing&, const CCharString&) const{abort();}
void EntityBeginLoadingBasicAnimations(const CScriptThing&) const{abort();}
bool EntityCastForcePush(const CScriptThing&, bool) const{abort();}
void EntityCastLightningAtTarget(const CScriptThing&, const CScriptThing&) const{abort();}
void BeginLoadingMesh(const CCharString&) const{abort();}
bool EntityWillTeleportToArea(const CScriptThing&, C3DVector, float, float) const{abort();}
void EntityStartScreamerSuperAttackThing(const CScriptThing&, const CScriptThing&) const{abort();}
void EntityEndScreamerSuperAttackThing(const CScriptThing&) const{abort();}
void SetHeroGuideToShowQuestCardsWhenSpokenTo(bool){abort();}
void SetLightColour(const CScriptThing&, const CRGBColour&) const{abort();}
void CreatureGeneratorSetFamily(const CScriptThing&, const CCharString&) const{abort();}
void CreatureGeneratorTrigger(const CScriptThing&) const{abort();}
void CreatureGeneratorSetAlwaysCreateCreaturesOnTrigger(const CScriptThing&, bool) const{abort();}
bool CreatureGeneratorIsDepleted(const CScriptThing&) const{abort();}
bool CreatureGeneratorIsDestroyed(const CScriptThing&) const{abort();}
void CreatureGeneratorSetGeneratedCreatureScriptName(const CScriptThing&, const CCharString&) const{abort();}
void CreatureGeneratorSetNumTriggers(const CScriptThing&, long) const{abort();}
long CreatureGeneratorGetNumGeneratedCreatures(const CScriptThing&) const{abort();}
bool CreatureGeneratorAreAllCreaturesAlive(const CScriptThing&) const{abort();}
void CreatureGeneratorAddTriggerer(const CScriptThing&, const CScriptThing&) const{abort();}
void CreatureGeneratorRemoveTriggerer(const CScriptThing&, const CScriptThing&) const{abort();}
void SetCreatureGeneratorEnabled(const CScriptThing&, bool) const{abort();}
void SetCreatureGeneratorsEnabled(const CCharString&, bool) const{abort();}
void SetCreatureGeneratorsEnabledDuringScript(const CCharString&, bool) const{abort();}
void SetCreatureGeneratorsCreatureGroupAsEnabled(ECreatureGroup, bool) const{abort();}
bool IsCreatureGenerationEnabledForRegion(const CCharString&) const{abort();}
bool IsCreatureFlying(const CScriptThing&) const{abort();}
void SetTeleporterAsActive(const CScriptThing& h,bool on) const{CHECK(on&&id(h)==6+matching&&enabled++==0);}
bool IsTeleporterActive(const CScriptThing&) const{abort();}
void SetTeleportingAsActive(bool) const{abort();}
bool IsTeleportingActive() const{abort();}
void SetRegionExitAsActive(const CScriptThing&, bool) const{abort();}
void SetRegionEntranceAsActive(const CScriptThing&, bool) const{abort();}
void SetRegionTextDisplayAsActive(bool) const{abort();}
void SetHeroSleepingAsEnabled(bool) const{abort();}
bool IsHeroSleepingEnabled() const{abort();}
void SetExperienceSpendingAsEnabled(bool) const{abort();}
void SetMoralityChangingAsEnabled(bool) const{abort();}
void SetSummonerDeathExplosionAffectsHero(bool) const{abort();}
CScriptThing GetNearestEnabledDiggingSpot(const CScriptThing&) const{abort();}
bool IsDiggingSpotEnabled(const CScriptThing&) const{abort();}
bool IsDiggingSpotHidden(const CScriptThing&) const{abort();}
void SetDiggingSpotAsHidden(const CScriptThing&, bool) const{abort();}
bool CheckForCameraMessage(const CCharString&) const{abort();}
void WaitForCameraMessage(const CCharString&) const{abort();}
void SetThingAsConscious(const CScriptThing&, bool, const CCharString&) const{abort();}
void SetFireToThing(const CScriptThing&) const{abort();}
void ExtinguishFiresOnThing(const CScriptThing&) const{abort();}
bool IsThingOnFire(const CScriptThing&) const{abort();}
void AddItemToContainer(const CScriptThing&, const CCharString&) const{abort();}
void RemoveItemFromContainer(const CScriptThing&, const CCharString&) const{abort();}
void EntitySetDeathContainerAsEnabled(const CScriptThing&, bool) const{abort();}
void GetItemDefNamesFromContainer(const CScriptThing&, std::vector<CCharString,std::allocator<CCharString> >&) const{abort();}
void SetCreatureBrain(const CScriptThing&, const CCharString&) const{abort();}
void EntitySetStategroupEnabled(const CScriptThing&, const CCharString&, bool) const{abort();}
void EntitySetAllStategroupsEnabled(const CScriptThing&, bool) const{abort();}
void EntitySetCombatEnabled(const CScriptThing&, bool) const{abort();}
void EntitySetSleepEnabled(const CScriptThing&, bool) const{abort();}
void EntitySetOpinionReactionsEnabled(const CScriptThing&, bool) const{abort();}
void EntitySetDeedReactionsEnabled(const CScriptThing&, bool) const{abort();}
void DebugGetAllTextEntriesForTargetedThing(std::set<unsigned long,std::less<unsigned long>,std::allocator<unsigned long> >&) const{abort();}
void EntitySetThingAsEnemyOfThing(const CScriptThing&, const CScriptThing&) const{abort();}
void EntityUnsetThingAsEnemyOfThing(const CScriptThing&, const CScriptThing&) const{abort();}
void EntitySetThingAsAllyOfThing(const CScriptThing&, const CScriptThing&) const{abort();}
void EntityUnsetThingAsAllyOfThing(const CScriptThing&, const CScriptThing&) const{abort();}
void EntitySetInFaction(const CScriptThing&, const CCharString&) const{abort();}
void SetFactionAsAlliedToFaction(const CCharString&, const CCharString&) const{abort();}
void SetFactionAsNeutralToFaction(const CCharString&, const CCharString&) const{abort();}
void SetFactionAsEnemyToFaction(const CCharString&, const CCharString&) const{abort();}
bool AreEntitiesEnemies(const CScriptThing&, const CScriptThing&) const{abort();}
EOpinionAttitudeType GetNextInOpinionAttitudeGraph(EOpinionAttitudeType) const{abort();}
void GetOpinionAttitudeAsString(EOpinionAttitudeType, CCharString&) const{abort();}
EOpinionAttitudeType EntityGetOpinionAttitudeToPlayer(const CScriptThing&) const{abort();}
void EntityGetOpinionAttitudeToPlayerAsString(const CScriptThing&, CCharString&) const{abort();}
float EntityGetOpinionOfPlayer(const CScriptThing&, EOpinion) const{abort();}
void EntitySetOpinionReactionMask(const CScriptThing&, long) const{abort();}
void EntitySetOpinionReactionMask(const CScriptThing&, const CCharString&) const{abort();}
void EntitySetOpinionDeedMask(const CScriptThing&, long) const{abort();}
void EntitySetOpinionDeedMask(const CScriptThing&, const CCharString&) const{abort();}
void EntitySetOpinionDeedTypeEnabled(const CScriptThing&, EOpinionDeedType, bool) const{abort();}
void EntitySetOpinionAttitudeEnabled(const CScriptThing&, EOpinionAttitudeType, bool) const{abort();}
void EntitySetOpinionReactionEnabled(const CScriptThing&, EOpinionReactionType, bool) const{abort();}
void EntitySetPersonalityOverride(const CScriptThing&, const CCharString&) const{abort();}
void EntitySetPersonalityOverride(const CScriptThing&, long) const{abort();}
void EntityClearPersonalityOverride(const CScriptThing&) const{abort();}
void EntitySetAsOpinionSource(const CScriptThing&, const CCharString&) const{abort();}
void EntitySetAsOpinionSource(const CScriptThing&, long) const{abort();}
void EntityUnsetAsOpinionSource(const CScriptThing&, bool) const{abort();}
void OpinionSourceSetAsExclusive(const CScriptThing&, bool) const{abort();}
void OpinionSourceSetAsAttentionGrabbing(const CScriptThing&, bool) const{abort();}
void EntityPostOpinionDeedToAll(const CScriptThing&, EOpinionDeedType) const{abort();}
void EntityPostOpinionDeedToRecipient(const CScriptThing&, EOpinionDeedType, const CScriptThing&) const{abort();}
void EntityPostOpinionDeedToRecipientVillage(const CScriptThing&, EOpinionDeedType, const CScriptThing&) const{abort();}
long EntityPostOpinionDeedKeepSearchingForWitnesses(const CScriptThing&, EOpinionDeedType, const CScriptThing&) const{abort();}
void RemoveOpinionDeedStillSearchingForWitnesses(const CScriptThing&, long) const{abort();}
bool IsDeedWitnessed(long) const{abort();}
bool CanThingBe_Seen_ByOtherThing(const CScriptThing&, const CScriptThing&) const{abort();}
bool CanThingBe_NearlySeen_ByOtherThing(const CScriptThing&, const CScriptThing&) const{abort();}
bool CanThingBe_Smelled_ByOtherThing(const CScriptThing&, const CScriptThing&) const{abort();}
bool CanThingBe_Heard_ByOtherThing(const CScriptThing&, const CScriptThing&) const{abort();}
bool IsThingAwareOfOtherThingInAnyWay(const CScriptThing&, const CScriptThing&) const{abort();}
void EntitySetAsAwareOfThing(const CScriptThing&, const CScriptThing&) const{abort();}
void EntitySetSoundRadius(const CScriptThing&, float) const{abort();}
void EntitySetSmellRadius(const CScriptThing&, float) const{abort();}
void EntitySetSightRadius(const CScriptThing&, float) const{abort();}
void EntitySetExtendedSightRadius(const CScriptThing&, float) const{abort();}
void EntitySetGiveUpChaseRadius(const CScriptThing&, float) const{abort();}
float EntityGetHearingRadius(const CScriptThing&) const{abort();}
bool ManuallyTriggerTrap(const CScriptThing&) const{abort();}
bool ManuallyResetTrap(const CScriptThing&) const{abort();}
void SetTimeOfDay(float) const{abort();}
long GetTimeOfDay() const{abort();}
void SetTimeAsStopped(bool, long&) const{abort();}
void FastForwardTimeTo(float, float) const{abort();}
bool IsTimeOfDayBetween(long, long) const{abort();}
long GetDayOfWeek() const{abort();}
long GetDayCount() const{abort();}
long GetWorldFrame() const{abort();}
long GetConstantFPS() const{abort();}
CCharString GetActiveQuestName() const{++requested;return CCharString("BreakSiege");}
void TransitionToTheme(const CCharString&, float) const{abort();}
void ResetToDefaultTheme(float) const{abort();}
void TransitionToThemeAllInternals(const CCharString&, float) const{abort();}
void ResetToDefaultThemeAllInternals(float) const{abort();}
void TransitionToThemeExternals(const CCharString&, float) const{abort();}
void ResetToDefaultThemeExternals(float) const{abort();}
void SetEnvironmentThemeWeightAllChannels(const CCharString&, float) const{abort();}
void SetEnvironmentThemeWeightAllInternals(const CCharString&, float) const{abort();}
void SetEnvironmentThemeWeightExternals(const CCharString&, float) const{abort();}
void SetSoundThemesAsEnabledForRegion(const CCharString&, bool) const{abort();}
void SetAllSoundsAsMuted(bool) const{abort();}
void* RadialBlurFadeTo(float, C3DVector, float, C3DVector, float, float, float) const{abort();}
void* RadialBlurFadeTo(float, float, float, float, float, float, float) const{abort();}
void RadialBlurFadeOut(float, void*) const{abort();}
bool IsRadialBlurFadeActive() const{abort();}
void CancelRadialBlurFade() const{abort();}
void RadialBlurSetCenterWorldPos(void*, const C3DVector&) const{abort();}
void* DisplacementMonochromeEffectColourFadeTo(float, const CRGBFloatColour&) const{abort();}
void DisplacementMonochromeEffectColourFadeOut(float, void*) const{abort();}
void* ScreenFilterFadeTo(float, float, float, float, float, const CRGBFloatColour&, const std::vector<CScreenFilterSThingByPass,std::allocator<CScreenFilterSThingByPass> >&) const{abort();}
void ScreenFilterFadeOut(float, void*) const{abort();}
void SetThingAndCarriedItemsNotAffectedByScreenFilter(CScriptThing&, void*) const{abort();}
void UnSetThingAndCarriedItemsNotAffectedByScreenFilter(CScriptThing&) const{abort();}
bool IsGiftRomantic(const CCharString&) const{abort();}
bool IsGiftFriendly(const CCharString&) const{abort();}
bool IsGiftOffensive(const CCharString&) const{abort();}
bool IsThingABed(const CScriptThing&) const{abort();}
bool IsThingAChest(const CScriptThing&) const{abort();}
bool IsThingADoor(const CScriptThing&) const{abort();}
bool IsThingSmashable(const CScriptThing&) const{abort();}
bool IsThingSearchable(const CScriptThing&) const{abort();}
void ApplyScriptBrush(const CCharString&) const{abort();}
void EnableDecals(bool) const{abort();}
unsigned long PlayCriteriaSoundOnThing(const CScriptThing&, const CCharString&) const{abort();}
unsigned long PlaySoundOnThing(const CScriptThing&, const CCharString&) const{abort();}
unsigned long PlaySoundAtPos(const C3DVector&, const CCharString&) const{abort();}
unsigned long Play2DSound(const CCharString&) const{abort();}
bool IsSoundPlaying(unsigned long) const{abort();}
void EnableSounds(bool) const{abort();}
void StopSound(unsigned long) const{abort();}
void OverrideMusic(EMusicSetType, bool, bool) const{abort();}
void StopOverrideMusic(bool) const{abort();}
void CacheMusicSet(EMusicSetType) const{abort();}
void EnableDangerMusic(bool) const{abort();}
bool IsDangerMusicEnabled() const{abort();}
void StartCountdownTimer(float) const{abort();}
float GetCountdownTimer() const{abort();}
void AutoSaveCheckPoint() const{abort();}
void AutoSaveQuestStart() const{abort();}
void AutoSave() const{abort();}
void SetSavingAsEnabled(bool) const{abort();}
bool IsSavingEnabled() const{abort();}
void SetSaveGameMarkerPos(const C3DVector&) const{abort();}
void ResetToFrontEnd() const{abort();}
void SetGuildSealRecallLocation(const C3DVector&, float) const{abort();}
C3DVector GetGuildSealRecallPos() const{abort();}
float GetGuildSealRecallAngleXY() const{abort();}
void SetReadableObjectText(const CScriptThing&, const CWideString&) const{abort();}
void SetReadableObjectTextTag(const CScriptThing&, const CCharString&) const{abort();}
CWideString GetFormattedString(const CCharString&, const std::vector<CWideString,std::allocator<CWideString> >&) const{abort();}
CWideString GetTextString(const CCharString&) const{abort();}
void AddRumourCategory(const CCharString&) const{abort();}
void AddNewRumourToCategory(const CCharString&, const CCharString&) const{abort();}
void RemoveRumourCategory(const CCharString&) const{abort();}
void SetCategoryActivity(const CCharString&, bool) const{abort();}
void AddGossipVillage(const CCharString&, const CCharString&) const{abort();}
void AddGossipFactionToCategory(const CCharString&, const CCharString&) const{abort();}
void SetIsGossipForPlayer(const CCharString&, bool) const{abort();}
void SetIsGossipForPlayer(CCharString, bool){abort();}
void UpdateOnlineScore_Archery(float) const{abort();}
void UpdateOnlineScore_ChickenKick(float) const{abort();}
void UpdateOnlineScore_ChapelOrTemple(float) const{abort();}
void UpdateOnlineScore_FishingCompo(float) const{abort();}
void UpdateScore_FishingCompetition(float) const{abort();}
float GetBestTimePairs() const{abort();}
float GetBestTimeSorting() const{abort();}
long GetBestScoreBlackjack() const{abort();}
long GetBestScoreCoinGolfOakVale() const{abort();}
long GetBestScoreCoinGolfSnowSpire() const{abort();}
long GetBestScoreShoveHaPenny() const{abort();}
float GetBestTimeGuessTheAddition() const{abort();}
bool IsHeroInTavernGame() const{abort();}
long GetNumHousesOwned() const{abort();}
void StartSneaking() const{abort();}
long GetStealDuration(const CScriptThing&) const{abort();}
void SetUseableByHero(const CScriptThing&, bool) const{abort();}
void SetOwnedByHero(const CScriptThing&, bool) const{abort();}
void SetTavernTableAvailableForUse(const CScriptThing&, bool) const{abort();}
void SetIsThingTurncoatable(const CScriptThing&, bool) const{abort();}
void SetIsThingForcePushable(const CScriptThing&, bool) const{abort();}
void SetIsThingLightningable(const CScriptThing&, bool) const{abort();}
void SetIsThingEpicSpellable(const CScriptThing&, bool) const{abort();}
bool IsThingTurncoated(const CScriptThing&) const{abort();}
void AddCreatureScriptedMode(const CScriptThing&, const CCharString&) const{abort();}
void RemoveCreatureScriptedMode(const CScriptThing&) const{abort();}
void ForceShipsVisible() const{abort();}
bool GetSleepingPositionAndOrientationFromBed(const CScriptThing&, const CScriptThing&, C3DVector&, C3DVector&){abort();}
void SetBedAvailability(const CScriptThing&, bool){abort();}
void RepopulateVillage(const CScriptThing&) const{abort();}
void SmashAllWindowsWithinRadiusOfPoint(const C3DVector&, float){abort();}
CScriptThing SetResidency(const CScriptThing&, bool){abort();}
void SetThankingPhrase(CScriptThing, unsigned long){abort();}
unsigned long GetThankingPhrase(CScriptThing){abort();}
void ResetThankingPhrase(CScriptThing){abort();}
void SetIgnoringPhrase(CScriptThing, unsigned long){abort();}
unsigned long GetIgnoringPhrase(CScriptThing){abort();}
void ResetIgnoringPhrase(CScriptThing){abort();}
void SetWanderCentrePoint(CScriptThing, C3DVector){abort();}
C3DVector GetWanderCentrePoint(CScriptThing){abort();}
void ResetWanderCentrePoint(CScriptThing){abort();}
void SetWanderMinDistance(CScriptThing, float){abort();}
float GetWanderMinDistance(CScriptThing){abort();}
void ResetWanderMinDistance(CScriptThing){abort();}
void SetWanderMaxDistance(CScriptThing, float){abort();}
float GetWanderMaxDistance(CScriptThing){abort();}
void ResetWanderMaxDistance(CScriptThing){abort();}
void SetGossipCounter(CScriptThing, long){abort();}
long GetGossipCounter(CScriptThing){abort();}
void ResetGossipCounter(CScriptThing){abort();}
void SetMaxGossipPhrase(CScriptThing, long){abort();}
long GetMaxGossipPhrase(CScriptThing){abort();}
void ResetMaxGossipPhrase(CScriptThing){abort();}
void SetWarningPhrase(CScriptThing, unsigned long){abort();}
unsigned long GetWarningPhrase(CScriptThing){abort();}
void ResetWarningPhrase(CScriptThing){abort();}
void SetBeerRequestPhrase(CScriptThing, unsigned long){abort();}
unsigned long GetBeerRequestPhrase(CScriptThing){abort();}
void ResetBeerRequestPhrase(CScriptThing){abort();}
void SetScriptingStateGroup(CScriptThing, EScriptingStateGroups){abort();}
EScriptingStateGroups GetScriptingStateGroup(CScriptThing){abort();}
void ResetScriptingStateGroup(CScriptThing){abort();}
void SetMaxHeroReactionDistance(CScriptThing, float){abort();}
float GetMaxHeroReactionDistance(CScriptThing){abort();}
void ResetMaxHeroReactionDistance(CScriptThing){abort();}
void SetActionFrequency(CScriptThing, long){abort();}
long GetActionFrequency(CScriptThing){abort();}
void ResetActionFrequency(CScriptThing){abort();}
void SetActionFrequencyVariation(CScriptThing, float){abort();}
float GetActionFrequencyVariation(CScriptThing){abort();}
void ResetActionFrequencyVariation(CScriptThing){abort();}
void SetAction(CScriptThing, CCharString){abort();}
CCharString GetAction(CScriptThing){abort();}
void ResetAction(CScriptThing){abort();}
void SetFaceHeroForAction(CScriptThing, bool){abort();}
bool GetFaceHeroForAction(CScriptThing){abort();}
void ResetFaceHeroForAction(CScriptThing){abort();}
void SetTargetName(CScriptThing, CCharString){abort();}
CCharString GetTargetName(CScriptThing){abort();}
void ResetTargetName(CScriptThing){abort();}
void SetFollowDistance(CScriptThing, float){abort();}
float GetFollowDistance(CScriptThing){abort();}
void ResetFollowDistance(CScriptThing){abort();}
void SetAttackHeroOnSight(CScriptThing, bool){abort();}
bool GetAttackHeroOnSight(CScriptThing){abort();}
void ResetAttackHeroOnSight(CScriptThing){abort();}
void SetTimeToSpendHarassingHero(CScriptThing, long){abort();}
long GetTimeToSpendHarassingHero(CScriptThing){abort();}
void ResetTimeToSpendHarassingHero(CScriptThing){abort();}
void SetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing, float){abort();}
float GetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing){abort();}
void ResetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing){abort();}
void SetCombatNearbyBreakOffRange(CScriptThing, float){abort();}
float GetCombatNearbyBreakOffRange(CScriptThing){abort();}
void ResetCombatNearbyBreakOffRange(CScriptThing){abort();}
void SetStealStealableItems(CScriptThing, bool){abort();}
bool GetStealStealableItems(CScriptThing){abort();}
void ResetStealStealableItems(CScriptThing){abort();}
void SetRecoverStealableItems(CScriptThing, bool){abort();}
bool GetRecoverStealableItems(CScriptThing){abort();}
void ResetRecoverStealableItems(CScriptThing){abort();}
void SetTakeStealableItemToRandomDestination(CScriptThing, bool){abort();}
bool GetTakeStealableItemToRandomDestination(CScriptThing){abort();}
void ResetTakeStealableItemToRandomDestination(CScriptThing){abort();}
void SetKillSelfAndStealableItemAfterReachingDestination(CScriptThing, bool){abort();}
bool GetKillSelfAndStealableItemAfterReachingDestination(CScriptThing){abort();}
void ResetKillSelfAndStealableItemAfterReachingDestination(CScriptThing){abort();}
void SetAllowedToFollow(CScriptThing, bool){abort();}
bool GetAllowedToFollow(CScriptThing){abort();}
void ResetAllowedToFollow(CScriptThing){abort();}
void SetTableName(CScriptThing, CCharString){abort();}
CCharString GetTableName(CScriptThing){abort();}
void ResetTableName(CScriptThing){abort();}
void SetSeatName(CScriptThing, CCharString){abort();}
CCharString GetSeatName(CScriptThing){abort();}
void ResetSeatName(CScriptThing){abort();}
void SetDisableHeadLooking(CScriptThing, bool){abort();}
bool GetDisableHeadLooking(CScriptThing){abort();}
void ResetDisableHeadLooking(CScriptThing){abort();}
void SetIsPushableByHero(CScriptThing, bool){abort();}
bool GetIsPushableByHero(CScriptThing){abort();}
void ResetIsPushableByHero(CScriptThing){abort();}
void SetLookForFiniteTime(CScriptThing, bool){abort();}
bool GetLookForFiniteTime(CScriptThing){abort();}
void ResetLookForFiniteTime(CScriptThing){abort();}
void SetAvoidRegionExits(CScriptThing, bool){abort();}
bool GetAvoidRegionExits(CScriptThing){abort();}
void ResetAvoidRegionExits(CScriptThing){abort();}
void SetTargetingDistanceOffset(CScriptThing, float){abort();}
float GetTargetingDistanceOffset(CScriptThing){abort();}
void ResetTargetingDistanceOffset(CScriptThing){abort();}
void SetPlayerUsingMeleeDummies(bool){abort();}
bool GetPlayerUsingMeleeDummies(){abort();}
void SetPlayerUsingRangedDummies(bool){abort();}
bool GetPlayerUsingRangedDummies(){abort();}
void SetPlayerUsingWillDummies(bool){abort();}
bool GetPlayerUsingWillDummies(){abort();}
void SetCheapHeadLooking(bool){abort();}
bool GetCheapHeadLooking(){abort();}
void SetQuitTavernGame(bool){abort();}
bool GetQuitTavernGame(){abort();}
void SetPrizeTavernTable(bool){abort();}
bool GetPrizeTavernTable(){abort();}
void SetBettingActive(bool){abort();}
bool GetBettingActive(){abort();}
void SetBettingAccept(bool){abort();}
bool GetBettingAccept(){abort();}
void SetBettingAmount(long){abort();}
long GetBettingAmount(){abort();}
void SetCountBetMoneyDown(bool){abort();}
bool GetCountBetMoneyDown(){abort();}
void SetSpotTheAdditionBeaten(bool){abort();}
bool GetSpotTheAdditionBeaten(){abort();}
void SetGlobalTargetingDistanceOffset(float){abort();}
float GetGlobalTargetingDistanceOffset(){abort();}
void SetTradingPriceMult(float){abort();}
float GetTradingPriceMult(){abort();}
void SetBoastingEnabled(bool){abort();}
bool GetBoastingEnabled(){abort();}
void SetActiveGossipCategories(CCharString, bool){abort();}
bool* GetActiveGossipCategories(CCharString){abort();}
const std::map<CCharString,bool,std::less<CCharString>,std::allocator<std::pair<CCharString const,bool> > >& GetActiveGossipCategories(){abort();}
int GetActiveGossipCategoriesSize(){abort();}
void ClearActiveGossipCategories(){abort();}
bool* GetIsGossipForPlayer(CCharString){abort();}
const std::map<CCharString,bool,std::less<CCharString>,std::allocator<std::pair<CCharString const,bool> > >& GetIsGossipForPlayer(){abort();}
int GetIsGossipForPlayerSize(){abort();}
void ClearIsGossipForPlayer(){abort();}
void SetGossip(CCharString, CCharString, long){abort();}
CCharString GetGossip(CCharString, long){abort();}
const std::vector<CCharString,std::allocator<CCharString> >* GetGossip(CCharString){abort();}
int GetGossipSize(CCharString){abort();}
void ClearGossip(CCharString){abort();}
void RemoveGossip(CCharString){abort();}
void AddGossip(CCharString, CCharString){abort();}
void AddGossip(CCharString){abort();}
void SetGossipVillages(CCharString, CCharString, long){abort();}
CCharString GetGossipVillages(CCharString, long){abort();}
const std::vector<CCharString,std::allocator<CCharString> >* GetGossipVillages(CCharString){abort();}
int GetGossipVillagesSize(CCharString){abort();}
void ClearGossipVillages(CCharString){abort();}
void RemoveGossipVillages(CCharString){abort();}
void AddGossipVillages(CCharString, CCharString){abort();}
void AddGossipVillages(CCharString){abort();}
void SetGossipFactions(CCharString, CCharString, long){abort();}
CCharString GetGossipFactions(CCharString, long){abort();}
const std::vector<CCharString,std::allocator<CCharString> >* GetGossipFactions(CCharString){abort();}
int GetGossipFactionsSize(CCharString){abort();}
void ClearGossipFactions(CCharString){abort();}
void RemoveGossipFactions(CCharString){abort();}
void AddGossipFactions(CCharString, CCharString){abort();}
void AddGossipFactions(CCharString){abort();}
};

CGameScriptInterfaceBase* pDSTGame;
CCharString CScriptThing::NullString;C3DVector CScriptThing::NullCoord;
Quest::CQ_BreakSiegeScript(CScriptDataBase* d,CGameScriptInterfaceBase& g):CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>(d,g){}
void Quest::RegisterMain(){abort();} void Quest::Main(){abort();}void Quest::Init(){abort();}void Quest::OnPersist(CPersistContext&){abort();}
CScriptBase* Quest::CBanditSiegeLeader::GetParentScript()const{return &ParentClass;}
void Quest::CBanditSiegeLeader::Init(){abort();}void Quest::CBanditSiegeLeader::OnPredicateFail(){abort();}
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& p){CHECK(this==owner);valid=p();}
bool CEntityScriptBase::IsActiveThreadTerminating()const{CHECK(this==owner);++checks;return !valid||checks==stop||removed||frame>=14;}
bool CScriptThing::IsAlive()const{CHECK(id(*this)==0);return route!=3;}
CCharString CScriptThing::GetDataString()const{int i=id(*this)-6;CHECK(i==datas++&&i>=0&&i<tele);return CCharString(i>=matching?"KnotholeGlade":"Elsewhere");}
bool CScriptThing::MsgIsHitBy(const CCharString& n)const{CHECK(id(*this)==0&&frame>=5);if(eq(n,"SCRIPT_NAME_HERO"))return hit==1;CHECK(eq(n,""));return hit==4;}
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& n)const{CHECK(id(*this)==0&&eq(n,"SCRIPT_NAME_HERO"));return hit==2||hit==3;}
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a,const CCharString& n)const{CHECK(id(*this)==0&&eq(n,"SCRIPT_NAME_HERO")&&a==HERO_ABILITY_HEAL_LIFE_SPELL);return hit==3;}
bool CScriptThing::MsgIsTalkedToBy(const CCharString&)const{abort();return false;}
bool CScriptGameResourceObjectScriptedThingBase::IsValid()const{return !PImp.IsNull();}
void CScriptGameResourceObjectScriptedThingBase::Release(){CHECK(!PImp.IsNull());PImp.Reset(0);++releasecount;}
void Quest::SendBodyguardsToTheRightPlace(CCharString a,CCharString b){
 const char* aa[]={"BodyguardTeleportMarker1_BSGIVEN","BodyguardTeleportMarker1_BSINTRO1","BodyguardTeleportMarker1_BSINTRO2"};
 const char* bb[]={"BodyguardTeleportMarker2_BSGIVEN","BodyguardTeleportMarker2_BSINTRO1","BodyguardTeleportMarker2_BSINTRO2"};
 CHECK(guards<3&&eq(a,aa[guards])&&eq(b,bb[guards])&&guards==scenes);++guards;
}
void FABLE_FASTCALL RunCutsceneMacro(const CCharString& n,Cast& c,std::map<CCharString,bool>* f,std::map<CCharString,CCharString>* t,bool a,bool b){
 const char* keys[]={"CHIEF","GUARD","HERO","LEADER"}; const int nums[]={2,3,1,0};
 CHECK(!f&&!t&&!a&&b&&pauses==1&&!resumes&&fixes==1&&guards==scenes+1&&eq(n,scenes?"CS_BREAKSIEGE_INTRO":"CS_BREAKSIEGE_GIVEN"));CHECK(c.size()==(scenes?4:2));int idx=scenes?0:2;
 for(Cast::iterator it=c.begin();it!=c.end();++it,++idx){CHECK(idx<4&&eq((*it).first,keys[idx]));const Actor* p=static_cast<const Actor*>((*it).second.PImp.Get());if(route!=5||nums[idx]==0)CHECK(p&&p->number==nums[idx]);else CHECK(!p);}CHECK(idx==4);++scenes;
}

bool CScriptBase::IsActiveThreadTerminating(){abort();return false;}
static int run(SiegeGame& game,NScript::CQ_SunnyvaleMasterData& data,int r,int count,int match,int strike,int flags,int cancel){
 ++scenario;route=r;tele=count;matching=match;hit=strike;stop=cancel;valid=true;
 frame=checks=actors=freed=movies=mfreed=pauses=resumes=fixes=screens=scenes=guards=requested=removed=objective=enabled=firstclaim=reclaim=releasecount=fades=attached=datas=0;
 Quest parent(&data,game);quest=&parent;
 parent.BanditDemandsKnown=initiallyKnown=(flags&1)!=0;parent.QuestStartScreened=initiallyScreened=(flags&2)!=0;parent.AttackedBanditLeader=initiallyHit=(flags&4)!=0;
 parent.MissionSucceeded=parent.BanditSiegeStart=parent.StartSecondWave=parent.EndCutsceneDone=parent.HeroLetInTown=false;
 {CScriptThing me=thing(0);CCountedPointer<CEntityScriptBase> h=GetSiegeLeaderAllocator()(parent,&data,me);owner=h.Get();CHECK(owner->GetParentScript()==&parent);owner->Main();}
 CHECK(actors==freed&&movies==mfreed&&pauses==resumes&&fixes<=2&&screens<=1&&removed<=1);
 if(!cancel&&route!=3){CHECK(removed==int(route!=4)&&parent.BanditDemandsKnown&&parent.QuestStartScreened);CHECK(screens==int(!initiallyScreened)&&scenes==(initiallyKnown?0:2)&&guards==(initiallyKnown?0:3));CHECK(enabled==int(!initiallyKnown&&matching<count)&&objective==int(!initiallyKnown)&&attached==objective&&fades==objective);CHECK(parent.AttackedBanditLeader==(initiallyHit||hit==1||hit==2||hit==4));}
 if(route==3)CHECK(!actors&&!scenes&&!removed);return checks;
}
int main(){SiegeGame game;NScript::CQ_SunnyvaleMasterData data;pDSTGame=&game;
 for(int i=0;i<12;++i)keys[i].Reset(new CScriptThing);game.hero.PImp=keys[1];
 for(int r=0;r<6;++r)for(int flags=0;flags<8;++flags)for(int h=0;h<5;++h)for(int n=0;n<=3;++n)for(int pos=0;pos<=n;++pos){int end=run(game,data,r,n,pos,h,flags,0);if(h==0&&n==3&&pos==1)for(int t=1;t<=end;++t)run(game,data,r,n,pos,h,flags,t);}
 puts("00d21b40_TEST PASS");return 0;}
void CBaseObject::Validate() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
CScriptThing::CScriptThing(CScriptThing const& other) : PImp(other.PImp) {}
void CScriptGameResourceObjectScriptedThingBase::Wait(float) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(CScriptGameResourceObjectScriptedThingBase const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing &,EScriptEntityMoveType,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(CCharString const &,long,bool,bool,bool,bool,bool,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(CCharString const &,bool,bool,bool,bool,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(CCharString const &,bool,bool,bool,bool,bool,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::PerformExpression(CScriptThing const &,CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::Converse(CScriptGameResourceObjectScriptedThingBase const &,char const *) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(CScriptThing const &,char const *,CCharString const &,CCharString const &,CCharString const &,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::Speak(CScriptThing const &,unsigned long,ETextGroupSelectionMethod,bool,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(CScriptThing const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(CScriptThing const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::FollowThing(CScriptThing const &,float,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(CScriptThing const &,EScriptEntityMoveType,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(CScriptThing const &,float,EScriptEntityMoveType,bool,bool,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(C3DVector const &,float,EScriptEntityMoveType,bool,bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(CScriptThing const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(CScriptThing const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptGameResourceObjectScriptedThingBase::Validate() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptBase::OnPersist(CPersistContext &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptBase::~CScriptBase() {}
void CEntityScriptBase::OnInterrupted() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CEntityScriptBase::OnPredicateFail() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CEntityScriptBase::OnPersist(CPersistContext &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CEntityScriptBase::Init() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CEntityScriptBase::~CEntityScriptBase() {}
CScriptThing::CScriptThing() {}
CGameScriptInterfaceBase::~CGameScriptInterfaceBase() {}
void NScript::CQ_SunnyvaleMasterData::Init() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void NScript::CQ_SunnyvaleMasterData::OnPersist(CPersistContext &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
void CScriptBase::Init() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptBase::Main() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptBase::RegisterMain() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptBase::CScriptBase() {}
bool CScriptThing::IsEqualTo(CScriptThing const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsNull() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsDead() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
long CScriptThing::GetScriptCounter() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::DecrementScriptCounter() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::IncrementScriptCounter() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::UpdateThingAttachment() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::SetToKillOnLevelUnload(bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::SetActivationTriggerStatus(bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::GetActivationTriggerStatus() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::SetAsUsable(bool) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsSummonedCreature() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsOpenDoor() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsBeingCarriedBy(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsUsable() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsUnconscious() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsKicked() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgOnMoralityChanged(long &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedFlourish() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> > &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgTalkedToAnyone() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitFriendWithBareHands() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgOpenedChest() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedAnySpecialAbility() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgReceivedInventoryItem() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgReceivedMoney(long &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsKnockedOutBy(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptThing CScriptThing::MsgWhoHitMe() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(CCharString const &,float &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByWithWeapon(CCharString const &,CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByWithDecapitate(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsHitByWithFlourish(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsUsedBy(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CScriptThing CScriptThing::MsgWhoKilledMe() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsKilledBy(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::MsgIsTriggeredBy(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsAwareOfHero() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CScriptThing::IsSneaking() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
unsigned __int64 CScriptThing::GetPThingUniqueID() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CThing * CScriptThing::GetPThing() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
float CScriptThing::GetAngleXY() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CCharString CScriptThing::GetHomeMapName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CCharString CScriptThing::GetCurrentMapName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
C3DVector CScriptThing::GetHomePos() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
C3DVector const & CScriptThing::GetPos() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
C3DVector CScriptThing::GetFocalPos() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptThing::SetDataString(CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CCharString CScriptThing::GetDefName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CCharString const & CScriptThing::GetName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CBaseClass::~CBaseClass() {}
CBaseClass::CBaseClass() {}
CScriptDef::CScriptDef() {}
CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> > * CParentDefClassBase::GetPSubDefInfoMap() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::Validate(CValidateDefinitionInitBase const &,CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
unsigned long CScriptDef::GetSizeofClass() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptDef::Copy(CDefClassBase const *) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CScriptDef::Transfer(CPersistContext &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::PostTransfer() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CParentDefClassBase::IsParentDef() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefClassBase::CSubDefInfo * CParentDefClassBase::GetPSubDefInfo(CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefClassBase::CSubDefInfo const * CParentDefClassBase::GetPSubDefInfo(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CParentDefClassBase::RemoveSubDef(CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CParentDefClassBase::AddSubDef(CCharString const &,long,long) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CParentDefClassBase::SetInstantiationName(CDefString) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefString CParentDefClassBase::GetInstantiationName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CResource::ResetDebugMemoryInUse() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
unsigned long CResource::GetDebugMemoryInUse() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CResource::OnResourceLoadAborted() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CResource::CanAbortResourceLoad(long) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CResource::OnResourceLoaded() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CResource::IsResourceLoaded() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
unsigned long CResource::GetUnloadableMemory() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CDefClassBase::UnloadResource() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CIVCountedPointeeBase::Delete() const { CHECK(IVRefCount==0);delete this; }
CParentDefClassBase::~CParentDefClassBase() {}
CResource::CResource() { IVRefCount=1; }
CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> > * CDefClassBase::GetPSubDefInfoMap() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::InternalLoadBinary(CDataInputStream &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CDefClassBase::IsParentDef() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefClassBase::CSubDefInfo * CDefClassBase::GetPSubDefInfo(CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefClassBase::CSubDefInfo const * CDefClassBase::GetPSubDefInfo(CCharString const &) const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::RemoveSubDef(CCharString const &) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::AddSubDef(CCharString const &,long,long) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
void CDefClassBase::SetInstantiationName(CDefString) { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CDefString CDefClassBase::GetInstantiationName() const { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
bool CResource::UnloadResource() { printf("unexpected %s in scenario %d\n",__FUNCTION__,scenario);exit(3); }
CResource::~CResource() {}
void CScriptThing::SetFriendsWithEverythingFlag(bool){abort();}
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const {abort();return false;}
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&,const char*,ETextGroupSelectionMethod,bool,bool,bool){abort();}
CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const {abort();return CScriptThing();}