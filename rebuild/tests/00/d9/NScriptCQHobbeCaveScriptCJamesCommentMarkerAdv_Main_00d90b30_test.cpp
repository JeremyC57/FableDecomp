// Behaviour test for 0x00D90B30 CJamesCommentMarkerAdv::Main: runs the row's own function on a frame clock: the comment comes when the counter passes the delay, a refused comment sets the counter one second below it, James away or hobbes near start it again, and the nymph has to be dead.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "engine/C3DVector.h"

#include "fable_compiler.h"
class CCharString;
struct CScriptThingImpl;
void operator delete(void* p);
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
struct CScriptThingImpl {
 virtual void s00();
 virtual void s01();
 virtual void s02();
 virtual void s03();
 virtual void s04();
 virtual void s05();
 virtual void s06();
 virtual void s07();
 virtual void s08();
 virtual void s09();
 virtual void s10();
 virtual void s11();
 virtual void s12();
 virtual void s13();
 virtual void s14();
 virtual void s15();
 virtual void s16();
 virtual void s17();
 virtual void s18();
 virtual void s19();
 virtual void s20();
 virtual void s21();
 virtual void s22();
 virtual void s23();
 virtual void s24();
 virtual void s25();
 virtual void s26();
 virtual void s27();
 virtual void s28();
 virtual void s29();
 virtual void s30();
 virtual void s31();
 virtual void s32();
 virtual void s33();
 virtual void s34();
 virtual void s35();
 virtual void s36();
 virtual void s37();
 virtual void s38();
 virtual void s39();
 virtual void s40();
 virtual void s41();
 virtual void s42();
 virtual void s43();
 virtual void s44();
 virtual void s45();
 virtual void s46();
 virtual void s47();
 virtual void s48();
 virtual void s49();
 virtual void s50();
 virtual void s51();
 virtual void s52();
 virtual void s53();
 virtual void s54();
 virtual void s55();
 virtual void s56();
 virtual void s57();
 virtual void s58();
 virtual void s59();
 virtual void s60();
 virtual void s61();
 virtual void s62();
 virtual void s63();
 virtual void s64();
 virtual void s65();
 virtual void s66();
 virtual void s67();
 virtual void s68();
 virtual void s69();
 virtual void s70();
 virtual void s71();
 virtual void s72();
 virtual void s73();
 virtual void s74();
 virtual bool IsAlive() const;
};
inline bool CScriptThing::IsAlive() const { return PImp.Data && PImp.Data->IsAlive(); }
struct CScriptThingInline : CBaseClass {
 CCountedPointer<CScriptThingImpl> PImp;
 FABLE_FORCEINLINE ~CScriptThingInline() { }
};
struct CScriptThingLocal {
 void* vptr;
 CScriptThingImpl* Data;
 CCPPointerInfo* Info;
 const CScriptThing& Thing() const { return *reinterpret_cast<const CScriptThing*>(this); }
 void Destroy() { reinterpret_cast<CScriptThing*>(this)->CScriptThing::~CScriptThing(); }
 FABLE_FORCEINLINE void DestroyInline() { reinterpret_cast<CScriptThingInline*>(this)->CScriptThingInline::~CScriptThingInline(); }
};
#include "engine/CGameScriptInterface.h"
#include "engine/CIsThingAlive.h"
FABLE_FORCEINLINE NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& t) : Thing(t) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
namespace NScript {
}
class C2DCoordI;
class C2DVector;
class C3DVector;
class CCharString;
class CRGBColour;
class CRGBFloatColour;
class CRightHandedSet;
struct CScreenFilterSThingByPass;
class CScriptGameResourceObjectMovieBase;
class CScriptGameResourceObjectScriptedThingBase;
class CThing;
class CTimer;
class CWideString;
template<class T> class CArray;
class CCounter;
namespace std {template<class T> class allocator;template<class T> struct less;template<class A,class B>struct pair;template<class T,class A> class vector;template<class T,class A> class list;template<class T,class P,class A> class set;}
class CHeroLogBook { public: class CHeroLogBookEntry { public: typedef long ECategory; }; };
#include "engine/fable_nscript_forward.h"
struct GameCalls {virtual ~GameCalls();
virtual void Error(CCharString const &, CCharString const &, CCharString const &, unsigned long) const;
virtual void TraceMessage(CCharString const &) const;
virtual void Validate(void) const;
virtual void SetDebugCameraType(long) const;
virtual void DeactivateBoastUi(void) const;
virtual bool IsXbox(void) const;
virtual void NewScriptFrame(void) const;
virtual bool StartScriptingEntity(CScriptThing const &, CScriptGameResourceObjectScriptedThingBase &, EScriptAIPriority);
virtual bool IsEntityUnderScriptedControl(CScriptThing const &) const;
virtual bool IsActiveThreadTerminating(void) const;
virtual bool IsLevelLoaded(CCharString const &) const;
virtual bool IsRegionLoaded(CCharString const &) const;
virtual bool IsRegionLoadedAndPreloaded(CCharString const &) const;
virtual bool IsRegionDefLoaded(CCharString const &) const;
virtual CCharString const & GetRegionName(void) const;
virtual bool MsgIsLevelLoaded(CCharString const &) const;
virtual bool MsgIsLevelUnloaded(CCharString const &) const;
virtual bool MsgOnLevelLoaded(std::list<CCharString, std::allocator<CCharString> > &) const;
virtual bool MsgOnLevelUnloaded(std::list<CCharString, std::allocator<CCharString> > &) const;
virtual bool MsgIsRegionLoaded(CCharString const &) const;
virtual bool MsgIsRegionUnloaded(CCharString const &) const;
virtual bool MsgOnRegionLoaded(CCharString &) const;
virtual bool MsgOnRegionUnloaded(CCharString &) const;
virtual bool MsgOnRegionPreunload(CCharString &) const;
virtual bool MsgOnQuestCompleted(CCharString const &) const;
virtual bool MsgOnAnyQuestCompleted(CCharString &) const;
virtual bool MsgOnQuestFailed(CCharString const &) const;
virtual bool MsgOnQuestCompletedBeforeScreenShown(CCharString const &) const;
virtual bool MsgOnQuestFailedBeforeScreenShown(CCharString const &) const;
virtual bool MsgOnQuestAccepted(CCharString &) const;
virtual bool MsgOnFeatAccepted(long &) const;
virtual bool MsgIsBoastMade(long) const;
virtual bool MsgOnBoastMade(long &, CCharString &) const;
virtual bool MsgOnBoastsMade(std::vector<std::pair<long, CCharString>, std::allocator<std::pair<long, CCharString> > > &) const;
virtual void RemoveBoastMessage(void) const;
virtual bool IsQuestStartScreenActive(CCharString &) const;
virtual bool MsgOnLeavingQuestStartScreen(CCharString &) const;
virtual bool MsgOnLeavingExperienceSpendingScreen(void) const;
virtual long MsgIsQuestionAnsweredYesOrNo(void) const;
virtual bool MsgIsGameInfoClickedPast(void) const;
virtual bool MsgIsTutorialClickedPast(void) const;
virtual bool MsgIsActionModeButtonPressed(void) const;
virtual bool MsgOnExpressionPerformed(CCharString &) const;
virtual bool MsgIsCutSceneSkipped(void) const;
virtual void RemoveAllCutSceneSkippedMessages(void) const;
virtual bool MsgOnHeroHairTypeChanged(EClothingCoversArea, CCharString &) const;
virtual bool MsgOnHeroUsedTeleporter(CCharString &) const;
virtual bool MsgOnHeroUsedGuildSeal(void) const;
virtual bool MsgOnGameSavedManually(void) const;
virtual bool MsgOnHeroSlept(bool &) const;
virtual bool MsgOnHeroFiredRangedWeapon(void) const;
virtual bool MsgOnHeroCastSpell(EHeroAbility &) const;
virtual bool MsgOnHeroPickedPocket(CScriptThing &) const;
virtual bool MsgOnHeroPickedLock(CScriptThing &) const;
virtual bool MsgOnFishingGameFinished(CScriptThing &) const;
virtual bool MsgOnTavernGameFinished(CScriptThing const &) const;
virtual bool MsgOnHeroRewardedWithItemsFrom(CCharString &) const;
virtual bool MsgOnChestOpeningCancelled(void) const;
virtual void DontPopulateNextLoadedRegion(void) const;
virtual void GetWanderingPopulationScriptDefNameInCurrentRegion(CCharString &) const;
virtual void GetWanderingPopulationScriptDefNameInRegion(CCharString const &, CCharString &) const;
virtual bool IsHeroAllowedHenchmenInCurrentRegion(void) const;
virtual bool IsHeroAllowedHenchmenInRegion(CCharString const &) const;
virtual void PostAddScriptedEntities(void) const;
virtual bool IsPlayerHoldingUnsheatheRangedWeaponButton(void) const;
virtual bool IsPlayerHoldingLockTargetButton(void) const;
virtual bool IsPlayerHoldingFireRangedWeaponButton(void) const;
virtual bool IsPlayerHoldingFirstPersonTargetingButton(void) const;
virtual bool IsHeroInProjectileWeaponMode(void) const;
virtual CScriptThing & GetHero(void);
virtual CScriptThing GetHeroTargetedThing(void) const;
virtual CScriptThing GetThingWithScriptName(CCharString const &, CCharString const &) const;
virtual CScriptThingLocal GetThingWithScriptName(CCharString const &) const;
virtual CScriptThing GetRandomThingWithScriptName(CCharString const &) const;
virtual long GetAllThingsWithScriptName(CCharString const &, std::vector<CScriptThing, std::allocator<CScriptThing> > &) const;
virtual long GetAllCreaturesInAreaWithScriptName(CCharString const &, C3DVector const &, float, std::vector<CScriptThing, std::allocator<CScriptThing> > &) const;
virtual CScriptThing GetNearestWithScriptName(CScriptThing const &, CCharString const &) const;
virtual CScriptThing GetFurthestWithScriptName(CScriptThing const &, CCharString const &) const;
virtual long GetAllThingsWithDefNameByDistanceFrom(CScriptThing const &, CCharString const &, std::vector<CScriptThing, std::allocator<CScriptThing> > &) const;
virtual long GetAllThingsWithDefName(CCharString const &, std::vector<CScriptThing, std::allocator<CScriptThing> > &) const;
virtual CScriptThing GetNearestWithDefName(CScriptThing const &, CCharString const &) const;
virtual CScriptThing GetFurthestWithDefName(CScriptThing const &, CCharString const &) const;
virtual CScriptThing GetThingWithUID(unsigned __int64) const;
virtual long GetAllCreaturesExcludingHero(std::vector<CScriptThing, std::allocator<CScriptThing> > &) const;
virtual long GetAllThingsInLevel(CCharString const &, std::vector<CScriptThing, std::allocator<CScriptThing> > &) const;
virtual bool IsThingWithThisUIDAlive(unsigned __int64) const;
virtual long RegisterTimer(void);
virtual void DeregisterTimer(long);
virtual void SetTimer(long, long);
virtual long GetTimer(long) const;
virtual CScriptThing CreateCreature(CCharString const &, C3DVector const &, CCharString const &, bool) const;
virtual CScriptThing CreateCreatureNearby(CCharString const &, C3DVector const &, float, CCharString const &, bool) const;
virtual CScriptThing CreateCreatureOnEntity(CCharString const &, CScriptThing const &, CCharString const &) const;
virtual CScriptThing TurnCreatureInto(CScriptThing const &, CCharString const &) const;
virtual void SetCreatureCreationDelayFrames(long);
virtual void ResetCreatureCreationDelayFrames(void);
virtual CScriptThing CreateObject(CCharString const &, C3DVector const &, CCharString const &) const;
virtual CScriptThing CreateObject(CCharString const &, C3DVector const &, float, CCharString const &) const;
virtual CScriptThing CreateObjectOnEntity(CCharString const &, CScriptThing const &, CCharString const &) const;
virtual CScriptThing CreateEffect(CCharString const &, CScriptThing const &, CCharString const &, CCharString const &, bool, bool) const;
virtual CScriptThing CreateEffect(CCharString const &, C3DVector const &, CCharString const &, float, bool, bool) const;
virtual CScriptThing CreateLight(C3DVector const &, CRGBColour const &, CCharString const &, float, float, bool) const;
virtual CScriptThing CreateExperienceOrb(C3DVector const &, long) const;
virtual CScriptThing CreateExplosion(CCharString const &, C3DVector const &, C3DVector const *, CCharString) const;
virtual CScriptThing CreatePhysicalBarrier(float, C3DVector const &, C3DVector const *, CCharString) const;
virtual CScriptThing CreateRumble(C3DVector const &, float, float, CCharString) const;
virtual void ClearAllRumbles(void) const;
virtual void RemoveThing(CScriptThing const &, bool, bool) const;
virtual void ShowOnScreenMessage(CCharString const &, float) const;
virtual void ShowOnScreenMessage(CCharString const &, CCharString const &, CCharString const &, float) const;
virtual void ShowOnScreenMessage(C2DVector const &, CCharString const &, CRGBColour const &, CCharString const &) const;
virtual void AddScreenMessage(CCharString const &, ETextGroupSelectionMethod) const;
virtual void AddScreenTitleMessage(CCharString const &, float, bool) const;
virtual void GiveHeroYesNoQuestion(CCharString const &, CCharString const &, CCharString const &, CCharString const &, bool) const;
virtual void DisplayGameInfo(CCharString const &) const;
virtual void DisplayGameInfoText(CWideString const &) const;
virtual bool IsSafeToDisplayGameInfo(void) const;
virtual bool DisplayTutorial(ETutorialCategory) const;
virtual bool IsTutorialSystemEnabled(void) const;
virtual void GiveHeroWeapon(CCharString const &, bool) const;
virtual void GiveHeroObject(CCharString const &, long, bool) const;
virtual void SetWeaponAsHerosActiveWeapon(CCharString const &) const;
virtual void GiveHeroItem(CScriptThing const &) const;
virtual bool GiveHeroItemsFromContainer(CScriptThing const &, bool) const;
virtual void TakeObjectFromHero(CCharString const &) const;
virtual void GiveHeroGold(long) const;
virtual long GetHeroGold(void) const;
virtual void GiveHeroExperience(long) const;
virtual void SetHeroAbleToGainExperience(bool) const;
virtual void SheatheHeroWeapons(void) const;
virtual void SetHeroWillAsUsable(bool) const;
virtual void SetHeroWeaponsAsUsable(bool) const;
virtual void SetWeaponOutCrimeEnabled(bool) const;
virtual void SetGuardsIgnoreCrimes(bool) const;
virtual void RemoveAllHeroWeapons(void) const;
virtual bool IsReportedOrUnreportedCrimeKnown(CScriptThing const &) const;
virtual void ConfiscateAllHeroItems(void) const;
virtual void ConfiscateAllHeroWeapons(void) const;
virtual void ConfiscateItemsOfTypeFromHero(CCharString const &) const;
virtual void ReturnAllConfiscatedItemsToHero(void) const;
virtual bool GiveHeroTutorial(ETutorialCategory) const;
virtual void MakeHeroCarryItemInHand(CCharString const &) const;
virtual void MakeHeroCarryItemInHand(CScriptThing const &, bool, bool) const;
virtual void AddTattooToHero(CCharString const &) const;
virtual void GiveHeroAbility(EHeroAbility, bool) const;
virtual bool IsPlayerZTargetingThing(CScriptThing const &) const;
virtual bool IsPlayerCreatureBlocking(void) const;
virtual bool IsPlayerCreatureReadyToFireProjectileWeapon(float &) const;
virtual long GetPlayerCreatureCombatMultiplier(void) const;
virtual long GetPlayerCreatureCombatMultiplierRunningNumHits(void) const;
virtual void ResetPlayerCreatureCombatMultiplier(void) const;
virtual bool IsPlayerCreatureFlourishEnabled(void) const;
virtual void SetPlayerCreatureOnlyTarget(CScriptThing const &) const;
virtual void ResetPlayerCreatureOnlyTarget(void) const;
virtual void RespawnHero(bool) const;
virtual void GiveHeroMorality(float) const;
virtual float GetHeroMorality(void) const;
virtual EMorality GetHeroMoralityCategory(void) const;
virtual void ChangeHeroMoralityDueToTheft(void) const;
virtual void ChangeHeroMoralityDueToPicklock(void) const;
virtual void GiveHeroRenownPoints(long) const;
virtual long GetHeroRenownLevel(void) const;
virtual bool IsHeroRenownLevelFull(void) const;
virtual void IncreaseHeroRenownLevel(void) const;
virtual long GetHeroStrengthLevel(void) const;
virtual long GetHeroSkillLevel(void) const;
virtual long GetHeroWillLevel(void) const;
virtual long GetHeroStatLevel(EHeroTrainableStatType) const;
virtual long GetHeroStatMax(EHeroTrainableStatType) const;
virtual void SetHeroAge(float) const;
virtual float GetHeroAge(void) const;
virtual void SetHeroAsTeenager(bool) const;
virtual void SetHeroAsApprentice(bool) const;
virtual float GetDistanceHeroCanBeHeardFrom(void) const;
virtual long GetHeroRoughExperienceLevel(void) const;
virtual long GetHeroExperienceAvailableToSpend(void) const;
virtual float GetHeroFatness(void) const;
virtual float GetHeroScariness(void) const;
virtual float GetHeroAttractiveness(void) const;
virtual float GetHeroWillEnergyLevel(void) const;
virtual void SetHeroWillEnergyLevel(float) const;
virtual void SetHeroWillEnergyAsAbleToRefill(bool) const;
virtual long GetNumberOfItemsOfTypeInInventory(CCharString const &) const;
virtual bool IsObjectInThingsPossession(CCharString const &, CScriptThing const &) const;
virtual bool IsHeroHandLampLit(void) const;
virtual void SetHeroHandLampAsLit(bool) const;
virtual bool IsWearingClothingItem(CScriptThing const &, CCharString const &) const;
virtual bool IsHeroNaked(void) const;
virtual void RemoveHeroClothing(void) const;
virtual void SetHeroAsWearing(CCharString const &) const;
virtual void ChangeHeroHairstyle(CCharString const &) const;
virtual void RemoveHeroHairstyle(void) const;
virtual bool IsWearingHairstyle(CScriptThing &, CCharString const &) const;
virtual bool IsPlayerCarryingItemOfType(CCharString const &) const;
virtual bool IsPlayerWieldingWeapon(void) const;
virtual bool IsEntityWieldingWeapon(CScriptThing const &) const;
virtual bool IsEntityWieldingMeleeWeapon(CScriptThing const &) const;
virtual bool IsEntityWieldingRangedWeapon(CScriptThing const &) const;
virtual bool GetPreviouslyWieldedMeleeWeaponName(CCharString &) const;
virtual bool GetPreviouslyWieldedRangedWeaponName(CCharString &) const;
virtual bool IsEntityAbleToAttack(CScriptThing const &) const;
virtual CScriptThing EntityGetThingInPrimarySlot(CScriptThing const &) const;
virtual void ApplyHeroPenaltyForDeath(void) const;
virtual void GiveHeroTitle(CCharString const &) const;
virtual EHeroTitle GetHeroTitle(void) const;
virtual void EntitySetAsMarryable(CScriptThing const &, bool) const;
virtual void EntitySetAsAbleToRegionFollowWhenMarried(CScriptThing const &, bool) const;
virtual void EntityForceMarriageToHero(CScriptThing const &, bool) const;
virtual bool IsEntityMarriedToHero(CScriptThing const &) const;
virtual bool IsEntityMarriable(CScriptThing const &) const;
virtual bool GetHeroHasMarried(void) const;
virtual bool GetHeroHasCurrentMarriage(void) const;
virtual bool GetHeroHasDivorcedMarriage(void) const;
virtual bool GetHeroHasChildren(void) const;
virtual bool GetHeroHasMurderedWife(void) const;
virtual bool IsHeroChild(void) const;
virtual void CancelHeroTeleportEffects(void) const;
virtual long GetNumberOfTimesHeroHasHadSex(void) const;
virtual void SetNumberOfTimesHeroHasHadSex(long) const;
virtual void SetHeroAsHavingHadSex(bool) const;
virtual void SetHeroAsHavingHadGaySex(bool) const;
virtual void GiveThingHeroRewardItem(CScriptThing const &, CCharString const &, CCharString const &) const;
virtual void GiveThingItemInHand(CScriptThing const &, CCharString const &, bool) const;
virtual void GiveThingItemInSlot(CScriptThing const &, CCharString const &, CCharString const &) const;
virtual void GiveHeroExpression(CCharString const &, long, bool) const;
virtual bool HeroHasExpression(CCharString const &) const;
virtual bool IsHeroPerformingExpression(CCharString const &) const;
virtual bool IsDPadButtonHeldForExpression(CCharString const &) const;
virtual void EntityFollowThing(CScriptThing const &, CScriptThing const &, float, bool) const;
virtual void EntityStopFollowing(CScriptThing const &) const;
virtual bool GetFollowingEntityList(CScriptThing const &, std::vector<CScriptThing, std::allocator<CScriptThing> > &) const;
virtual bool GetHeroSummonedCreaturesList(std::vector<CScriptThing, std::allocator<CScriptThing> > &) const;
virtual bool GetPerceivingHeroEntityList(std::vector<CScriptThing, std::allocator<CScriptThing> > &) const;
virtual bool IsEntityFollowingHero(CScriptThing const &) const;
virtual void EntitySetAsAllowedToFollowHero(CScriptThing const &, bool) const;
virtual void EntitySetAsAllowedToChangeRegionFollowingState(CScriptThing const &, bool) const;
virtual void EntitySetAsRespondingToFollowAndWaitExpressions(CScriptThing const &, bool) const;
virtual void EntitySetAsMirroringHeroEnemyRelationsWhileFollowing(CScriptThing const &, bool) const;
virtual void TeleportAllFollowersToHeroPosition(void) const;
virtual void EntityTeleportToHeroPosition(CScriptThing const &) const;
virtual void SendEntityEvent(NEntityEvents::EEventType, CScriptThing const &, CScriptThing const &, CThing *) const;
virtual float GetWaterHeightAtPosition(C3DVector const &) const;
virtual bool IsFishingSpotEnabled(CScriptThing const &) const;
virtual void DisableFishingSpot(CScriptThing const &) const;
virtual void UpdateFishWeight(CScriptThing const &) const;
virtual float GetBestFishWeight(CCharString const &) const;
virtual void HeroGoFishing(bool) const;
virtual long GetHeroFishingLevel(void) const;
virtual void HeroGoDigging(void) const;
virtual void HeroStopDigging(void) const;
virtual void HeroPlayOracleMinigame(void) const;
virtual bool IsHeroPlayingOracleMinigame(void) const;
virtual bool HasHeroWonOracleMinigame(void) const;
virtual void HeroPlayFireheartMinigame(void) const;
virtual void HeroQuitFireheartMinigame(void) const;
virtual bool HasHeroForceQuitFireheartMinigame(void) const;
virtual float GetHeroHealth(void) const;
virtual float GetHeroHealthMax(void) const;
virtual float GetHeroHealthPercentage(void) const;
virtual long GetHeroWillEnergy(void) const;
virtual long GetHeroWillEnergyMax(void) const;
virtual long GetHeroWillEnergyPercentage(void) const;
virtual void ChangeHeroHealthBy(float, bool, bool) const;
virtual float GetHealth(CScriptThing const &) const;
virtual void ModifyThingHealth(CScriptThing const &, float, bool) const;
virtual void EntitySetMaxHealth(CScriptThing const &, float, bool) const;
virtual void SetThingAsKilled(CScriptThing const &) const;
virtual void GiveHeroNewQuestObjective(CCharString const &, unsigned long) const;
virtual void TellHeroQuestObjectiveCompleted(unsigned long) const;
virtual void TellHeroQuestObjectiveFailed(unsigned long) const;
virtual void AddQuestRegion(CCharString const &, CCharString const &) const;
virtual void SetQuestWorldMapOffset(CCharString const &, C2DCoordI const &) const;
virtual bool IsHeroOnQuest(void) const;
virtual void HeroReceiveMessageFromGuildMaster(CCharString const &, CCharString const &, bool, bool) const;
virtual void SetGuildMasterMessages(bool) const;
virtual void ActivateQuest(CCharString const &) const;
virtual void ActivateMultipleQuests(CArray<CCharString> const &) const;
virtual void ActivateQuestWithoutLoadingResources(CCharString const &) const;
virtual void ActivateMultipleQuestsWithoutLoadingResources(CArray<CCharString> const &) const;
virtual void DeactivateQuest(CCharString const &, unsigned long) const;
virtual void DeactivateQuestLater(CCharString const &, unsigned long) const;
virtual void PrepareQuestsWhenFinalQuestIsActivated(CCharString const &) const;
virtual void PrepareQuestsWhenFinalQuestIsCompleted(void) const;
virtual bool IsQuestActive(CCharString const &) const;
virtual bool IsQuestRegistered(CCharString const &) const;
virtual bool IsQuestCompleted(CCharString const &) const;
virtual bool IsQuestFailed(CCharString const &) const;
virtual void SetQuestAsCompleted(CCharString const &, bool, bool, bool) const;
virtual void SetQuestAsFailed(CCharString const &, bool, CWideString const &, bool) const;
virtual void SetQuestAsPersistent(CCharString const &, bool) const;
virtual CCharString const & GetExclusiveQuestScriptName(void) const;
virtual void AddQuestCard(CCharString const &, CCharString const &, bool, bool) const;
virtual void RemoveQuestCardFromGuild(CCharString const &) const;
virtual void RemoveQuestCardFromHero(CCharString const &) const;
virtual void GiveHeroQuestCardDirectly(CCharString const &, CCharString const &, bool) const;
virtual void SetQuestCardObjective(CCharString const &, CCharString const &, CCharString const &, CCharString const &) const;
virtual void SetQuestCardGoldReward(CCharString const &, long) const;
virtual void SetQuestCardRenownReward(CCharString const &, long) const;
virtual void RemoveAllAvailableQuestCardsFromGuild(void) const;
virtual void FailAllActiveQuests(void) const;
virtual void GetAllActiveQuestInfo(std::vector<CCharString, std::allocator<CCharString> > &, std::vector<CCharString, std::allocator<CCharString> > &) const;
virtual void AddFeatCard(long, CCharString const &, CCharString const &) const;
virtual void AddBoast(CCharString const &, long, long, long, bool, CCharString const &, long) const;
virtual void RemoveBoast(long, CCharString const &) const;
virtual void SetBoastAsFailed(long, CCharString const &) const;
virtual void SetBoastAsCompleted(long, CCharString const &) const;
virtual bool IsBoastTaken(long, CCharString const &) const;
virtual void AddLogBookEntry(CWideString const &, CWideString const &, CWideString const &, CHeroLogBook::CHeroLogBookEntry::ECategory) const;
virtual void KickOffQuestStartScreen(CCharString const &, bool, bool) const;
virtual void KickOffDeathScreen(void) const;
virtual void KickOffCreditsScreen(CCharString &) const;
virtual void SetPreferredQuickAccessItem(CCharString const &, long, long) const;
virtual CCharString GetDeathRecoveryMarkerName(void) const;
virtual void SetDeathRecoveryMarkerName(CCharString const &) const;
virtual void ResetDeathRecoveryMarkerNameToDefault(void) const;
virtual bool IsToFailQuestOnDeath(void) const;
virtual void SetWhetherToFailQuestOnDeath(bool) const;
virtual void ResetWhetherToFailQuestOnDeathToDefault(void) const;
virtual CScriptThing GetMostRecentValidUsedTarget(void) const;
virtual CCharString GetMostRecentValidUsedTargetName(void) const;
virtual void DisplayQuestInfo(bool) const;
virtual void SetQuestInfoName(char const *) const;
virtual void SetQuestInfoText(char const *) const;
virtual long AddQuestInfoBar(float, float, CRGBColour const &, CRGBColour const &, CCharString const &, CCharString const &, float) const;
virtual long AddQuestInfoBarHealth(CScriptThing const &, CRGBColour const &, CCharString const &, float) const;
virtual long AddQuestInfoTimer(CTimer const &, CCharString const &, float) const;
virtual long AddQuestInfoCounter(CCounter const &, CCharString const &, float) const;
virtual long AddQuestInfoCounter(CCharString const &, long, float) const;
virtual long AddQuestInfoCounterList(CCharString const &, long, float) const;
virtual long AddQuestInfoTick(CCharString const &, bool, float) const;
virtual long AddQuestInfoTick(EGameAction, bool, float) const;
virtual void UpdateQuestInfoBar(long, float, float, float) const;
virtual void ChangeQuestInfoBarColour(long, CRGBColour const &, CRGBColour const &) const;
virtual void UpdateQuestInfoTimer(long, float) const;
virtual void UpdateQuestInfoCounter(long, long, long) const;
virtual void UpdateQuestInfoCounterList(long, long, long) const;
virtual void UpdateQuestInfoTick(long, bool) const;
virtual void RemoveQuestInfoElement(long) const;
virtual void RemoveAllQuestInfoElements(void) const;
virtual void DisplayTime(bool) const;
virtual void DisplayMoneyBag(bool) const;
virtual void DisplayMiniGameInfo(bool, EMiniGameType) const;
virtual void UpdateMiniGameInfoBar(float) const;
virtual bool IsEntityPickPocketable(CScriptThing const &) const;
virtual bool IsEntityPickLockable(CScriptThing const &) const;
virtual bool IsEntityStealable(CScriptThing const &) const;
virtual void EntitySetAsPickPocketed(CScriptThing const &) const;
virtual void EntitySetAsPickLocked(CScriptThing const &) const;
virtual void EntitySetAsStolen(CScriptThing const &) const;
virtual void MiniMapAddMarker(CScriptThing const &, CCharString const &) const;
virtual void MiniMapSetMarkerGraphic(CScriptThing const &, CCharString const &) const;
virtual void MiniMapRemoveMarker(CScriptThing const &) const;
virtual void MiniMapRemoveAllMarkers(void) const;
virtual void MiniMapAllowRouteBetweenRegions(CCharString const &, CCharString const &, bool) const;
virtual void MiniMapSetAsEnabled(bool) const;
virtual void EntitySetAsHiddenOnMiniMap(CScriptThing const &, bool) const;
virtual void SetHUDEnabled(bool) const;
virtual bool TextEntryExists(CCharString const &) const;
virtual CCharString GetValidTextEntryNameWithAttitude(CScriptThing const &, CCharString const &) const;
virtual void SetThingHasInformation(CScriptThing const &, bool, bool, bool) const;
virtual void ClearThingHasInformation(CScriptThing const &) const;
virtual void EntitySetWillBeUsingNarrator(CScriptThing const &, CCharString const &) const;
virtual void EntityResetAsPureAINarrator(CScriptThing const &) const;
virtual long AddNewConversation(CScriptThing const &, bool, bool) const;
virtual void AddPersonToConversation(long, CScriptThing const &) const;
virtual void AddLineToConversation(long, CCharString const &, bool, CScriptThing const &, CScriptThing const &) const;
virtual void RemoveConversation(long, bool) const;
virtual bool IsConversationActive(long) const;
virtual void PlayAVIMovie(CCharString const &) const;
virtual void StartMovieSequence(CCharString const &, CScriptGameResourceObjectMovieBase &);
virtual void FixMovieSequenceCamera(bool) const;
virtual void FadeScreenOutUntilNextCallToFadeScreenIn(float, float);
virtual bool FadeScreenOut(float, float, CRGBColour);
virtual void FadeScreenIn(void);
virtual bool IsScreenFadingOut(void) const;
virtual void Pause(float) const;
virtual void EndCutFade(void);
virtual void EndLetterBox(void);
virtual void PauseAllNonScriptedEntities(bool);
virtual void PauseAllEntities(bool);
virtual void SetAllowScreenFadingOnNextRegionChange(bool);
virtual void SetAllowScreenFadingIfAlreadyFaded(bool);
virtual void SetToKeepHeroAbilitiesDuringCutscenes(bool) const;
virtual void SetToDisplayTutorialsDuringCutscenes(bool) const;
virtual void SetCutsceneMode(bool, bool) const;
virtual bool IsInCutscene(void) const;
virtual void SetCutsceneSkippable(bool) const;
virtual void SetCutsceneSkippableWhilePaused(bool) const;
virtual void SetCutsceneActionMode(bool, CCharString const &) const;
virtual void PreloadNewScene(float) const;
virtual void StartProgressDisplay(void) const;
virtual void StopProgressDisplay(void) const;
virtual void SetScreenMessagesEnabled(bool) const;
virtual bool IsHeroControlledByPlayer(void) const;
virtual bool IsInMovieSequence(void) const;
virtual void CancelAbilitiesForCutscene(void) const;
virtual void ResumeAbilitiesForCutscene(void) const;
virtual void CancelUsingAbility(EHeroAbility) const;
virtual void SetAbilityAvailability(EHeroAbility, bool) const;
virtual void SetEnvironmentalEffectsAlwaysUpdate(bool) const;
virtual void SetDeadCreaturesAndExperienceOrbsAndDropBagsAsHidden(bool) const;
virtual void RemoveDeadCreature(CCharString const &) const;
virtual void CameraSetCameraPreloadFlag(bool) const;
virtual void CameraCircleAroundThing(CScriptThing const &, C3DVector const &, float) const;
virtual void CameraCircleAroundPos(C3DVector const &, C3DVector const &, float) const;
virtual void CameraMoveToPosAndLookAtPos(C3DVector const &, C3DVector const &, float) const;
virtual void CameraMoveToPosAndLookAtThing(C3DVector const &, CScriptThing const &, float) const;
virtual void CameraMoveBetweenLookingAt(C3DVector const &, C3DVector const &, C3DVector const &, float, float) const;
virtual void CameraMoveBetweenLookingAt(C3DVector const &, C3DVector const &, CScriptThing const &, float, float) const;
virtual void CameraMoveBetweenLookFromAndLookTo(C3DVector const &, C3DVector const &, C3DVector const &, C3DVector const &, float) const;
virtual void CameraUseCameraPoint(CCharString const &, CScriptThing const &, float, long, long) const;
virtual void CameraUseCameraPoint(CScriptThing const &, CScriptThing const &, float, long, long) const;
virtual void CameraUseCameraPoint(CCharString const &, C3DVector const *, CRightHandedSet const *, float, long, long) const;
virtual void CameraUseCameraPoint(CScriptThing const &, C3DVector const *, CRightHandedSet const *, float, long, long) const;
virtual void CameraDoConversation(CScriptThing const &, CScriptThing const &, ECameraOp, bool) const;
virtual void CameraDefault(void);
virtual void CameraResetToViewBehindHero(float);
virtual bool IsCameraInScriptedMode(void) const;
virtual void CameraUseScreenEffect(float, float, float) const;
virtual void CameraCancelScreenEffect(void) const;
virtual bool IsCameraPosOnScreen(C3DVector const &) const;
virtual float GetGameAngleXY(void) const;
virtual void CameraEarthquakeIntensityAtPos(C3DVector const &, float, float) const;
virtual void CameraShake(float, float) const;
virtual void OpenDoor(CScriptThing const &) const;
virtual void CloseDoor(CScriptThing const &) const;
virtual void OpenHouseDoors(CScriptThing const &) const;
virtual void CloseHouseDoors(CScriptThing const &) const;
virtual void JamDoor(CScriptThing const &) const;
virtual void SetDoorTriggerType(CScriptThing const &, EDoorTriggerType) const;
virtual void OverrideAutomaticHouseLocking(CScriptThing const &, bool) const;
virtual void SetHouseOwnedByPlayer(CScriptThing const &, bool, bool) const;
virtual void SetBuyableHouseAsScripted(CScriptThing const &, bool) const;
virtual bool IsChestOpen(CScriptThing const &) const;
virtual bool OpenChest(CScriptThing const &, bool) const;
virtual void CloseChest(CScriptThing const &) const;
virtual long GetNumberOfKeysNeededToUnlockChest(CScriptThing const &, CCharString &) const;
virtual void DisplayLockedChestMessage(CScriptThing const &) const;
virtual void SetTrophyAsMountable(CScriptThing const &, bool) const;
virtual void SetVillageLimbo(CScriptThing const &, bool) const;
virtual void SetCreatureNotReload(CScriptThing const &) const;
virtual bool IsSleepingTime(CScriptThing const &) const;
virtual void EnableGuards(CScriptThing const &, bool) const;
virtual void EnableVillagerDefTypes(CScriptThing const &, bool, CCharString const &) const;
virtual CScriptThing TryToRespawnDefNamed(CScriptThing const &, CCharString const &, C3DVector const &) const;
virtual void ClearHeroEnemyOfGuards(CScriptThing const &) const;
virtual void SetThingAsUsable(CScriptThing const &, bool) const;
virtual void SetThingHomeBuilding(CScriptThing const &, CScriptThing const &) const;
virtual void SetVillageAttitude(CScriptThing const &, EScriptVillageAttitude) const;
virtual void AddCrimeCommitted(CScriptThing const &, ECrime, bool, CScriptThing const *, CScriptThing const *, EOpinionPostDeedType) const;
virtual void GiveThingBestEnemyTarget(CScriptThing const &, CScriptThing const &) const;
virtual void ClearThingBestEnemyTarget(CScriptThing const &) const;
virtual void EntitySetInLimbo(CScriptThing const &, bool, bool) const;
virtual bool IsEntityInLimbo(CScriptThing const &) const;
virtual bool EntityGetShotStrikePos(CScriptThing const &, C3DVector &) const;
virtual void EntitySetNegateAllHits(CScriptThing const &, bool) const;
virtual void EntitySetEvadeAllHits(CScriptThing const &, bool) const;
virtual void EntitySetAbleToBeEngagedInCombat(CScriptThing const &, bool) const;
virtual void EntitySetAlwaysBlockAttacksFromThing(CScriptThing const &, CScriptThing const &, bool) const;
virtual void EntitySetAttackThingImmediately(CScriptThing const &, CScriptThing const &, bool, bool) const;
virtual void EntitySetCombatType(CScriptThing const &, CCharString const &) const;
virtual void EntityResetCombatTypeToDefault(CScriptThing const &) const;
virtual void EntitySetMaxNumberOfAttackers(CScriptThing const &, long) const;
virtual void EntityClearMaxNumberOfAttackers(CScriptThing const &) const;
virtual void EntityAttachToScript(CScriptThing const &, CCharString const &) const;
virtual void EntitySetCombatAbility(CScriptThing const &, float) const;
virtual void EntitySetRangedTarget(CScriptThing const &, CScriptThing const &) const;
virtual void EntityClearRangedTarget(CScriptThing const &) const;
virtual void EntitySetTargetable(CScriptThing const &, bool) const;
virtual void EntitySetTargetingType(CScriptThing const &, ETargetingType) const;
virtual void EntitySetTargetingValidTargetWithoutLOS(CScriptThing const &, bool) const;
virtual void EntityTeleportToThing(CScriptThing const &, CScriptThing const &, bool) const;
virtual void EntityTeleportToPosition(CScriptThing const &, C3DVector const &, float, bool, bool) const;
virtual void EntitySetFacingAngle(CScriptThing const &, float, bool) const;
virtual void EntitySetFacingAngleTowardsThing(CScriptThing const &, CScriptThing const &, bool) const;
virtual void EntitySetPerceptionVariables(CScriptThing const &, float, float, float) const;
virtual void SetThingPersistent(CScriptThing const &, bool) const;
virtual void EntitySetThingAsWantingMoney(CScriptThing const &, long) const;
virtual void EntitySetAppearanceMorphSeed(CScriptThing const &, long) const;
virtual void SetEntityAsRegionFollowing(CScriptThing const &, CScriptThing const &, bool) const;
virtual void SetEntityAsFollowingHeroThroughTeleporters(CScriptThing const &, bool) const;
virtual void EntitySetAppearanceSeed(CScriptThing const &, unsigned long) const;
virtual void EntityGetAppearanceSeed(CScriptThing const &, unsigned long &) const;
virtual void EntitySetAsForSale(CScriptThing const &, bool) const;
virtual void EntitySetStockItemPrice(CScriptThing const &, long) const;
virtual long EntityGetStockItemPrice(CScriptThing const &) const;
virtual void EntityPlayObjectAnimation(CScriptThing const &, CCharString const &, bool) const;
virtual void EntitySetMaxRunningSpeed(CScriptThing const &, float) const;
virtual void EntitySetMaxWalkingSpeed(CScriptThing const &, float) const;
virtual void EntityResetMaxRunningSpeed(CScriptThing const &) const;
virtual void EntityResetMaxWalkingSpeed(CScriptThing const &) const;
virtual void EntityAttachToVillage(CScriptThing const &, CScriptThing const &) const;
virtual void EntitySetAsSittingOnFloor(CScriptThing const &, bool) const;
virtual void EntitySetAsHavingBoundHands(CScriptThing &, bool) const;
virtual void EntitySetAsRemoveAllMovementBlockingModes(CScriptThing &) const;
virtual void EntitySetAsScared(CScriptThing const &, bool) const;
virtual void EntitySetAsDrunk(CScriptThing &, bool) const;
virtual void EntityForceToLookAtThing(CScriptThing const &, CScriptThing const &) const;
virtual void EntityForceToLookAtCamera(CScriptThing const &, bool) const;
virtual void EntityForceToLookAtNothing(CScriptThing const &) const;
virtual void EntityResetForceToLookAt(CScriptThing const &) const;
virtual void EntitySetShotAccuracyPercentage(CScriptThing const &, long) const;
virtual CScriptThing EntityGetStandingOnThing(CScriptThing const &) const;
virtual CScriptThing EntityGetStandingInsideBuilding(CScriptThing const &) const;
virtual void EntityDropGenericBox(CScriptThing const &) const;
virtual void EntitySheatheWeapons(CScriptThing const &, bool) const;
virtual void EntityUnsheatheWeapons(CScriptThing const &, bool) const;
virtual void EntityUnsheatheMeleeWeapon(CScriptThing const &, bool) const;
virtual void EntityUnsheatheRangedWeapon(CScriptThing const &, bool) const;
virtual void EntitySetAlpha(CScriptThing const &, float, bool) const;
virtual void EntitySetAsDrawable(CScriptThing const &, bool) const;
virtual void EntitySetCutsceneBehaviour(CScriptThing const &, ECutsceneBehaviour) const;
virtual ESex EntityGetSex(CScriptThing const &) const;
virtual void EntitySetAsAbleToWalkThroughSolidObjects(CScriptThing const &, bool) const;
virtual void EntitySetAsRespondToHit(CScriptThing const &, bool) const;
virtual void EntitySetAsDamageable(CScriptThing const &, bool) const;
virtual void EntitySetAsKillable(CScriptThing const &, bool, bool) const;
virtual void EntitySetAsLocked(CScriptThing const &, bool) const;
virtual void EntityDecapitate(CScriptThing const &) const;
virtual void EntityGiveGold(CScriptThing const &, long) const;
virtual void EntitySetAllowBossPhaseChanges(CScriptThing const &, bool) const;
virtual long EntityGetBossPhase(CScriptThing const &) const;
virtual void EntitySetBossPhase(CScriptThing const &, long) const;
virtual void EntityResetCreatureMode(CScriptThing const &) const;
virtual bool EntitySetAsReceivingEvents(CScriptThing const &, bool) const;
virtual void EntitySetAsToAddToComboMultiplierWhenHit(CScriptThing const &, bool) const;
virtual void EntitySetAsToAddToStatChangesWhenHit(CScriptThing const &, bool) const;
virtual void EntityLeaveCombatStance(CScriptThing const &) const;
virtual void EntitySetAsUseMovementInActions(CScriptThing const &, bool) const;
virtual void EntitySetAsDisplayingEmoteIcon(CScriptThing const &, bool) const;
virtual void EntitySetAsCollidableToThings(CScriptThing const &, bool) const;
virtual void EntityEnableGravity(CScriptThing const &, bool) const;
virtual void EntitySetLightAsOn(CScriptThing const &, bool) const;
virtual void EntityFadeOut(CScriptThing const &, float) const;
virtual void EntityFadeIn(CScriptThing const &, float) const;
virtual void EntityBeginLoadingAnimation(CScriptThing const &, CCharString const &) const;
virtual void EntityBeginLoadingBasicAnimations(CScriptThing const &) const;
virtual bool EntityCastForcePush(CScriptThing const &, bool) const;
virtual void EntityCastLightningAtTarget(CScriptThing const &, CScriptThing const &) const;
virtual void BeginLoadingMesh(CCharString const &) const;
virtual bool EntityWillTeleportToArea(CScriptThing const &, C3DVector, float, float) const;
virtual void EntityStartScreamerSuperAttackThing(CScriptThing const &, CScriptThing const &) const;
virtual void EntityEndScreamerSuperAttackThing(CScriptThing const &) const;
virtual void SetHeroGuideToShowQuestCardsWhenSpokenTo(bool);
virtual void SetLightColour(CScriptThing const &, CRGBColour const &) const;
virtual void CreatureGeneratorSetFamily(CScriptThing const &, CCharString const &) const;
virtual void CreatureGeneratorTrigger(CScriptThing const &) const;
virtual void CreatureGeneratorSetAlwaysCreateCreaturesOnTrigger(CScriptThing const &, bool) const;
virtual bool CreatureGeneratorIsDepleted(CScriptThing const &) const;
virtual bool CreatureGeneratorIsDestroyed(CScriptThing const &) const;
virtual void CreatureGeneratorSetGeneratedCreatureScriptName(CScriptThing const &, CCharString const &) const;
virtual void CreatureGeneratorSetNumTriggers(CScriptThing const &, long) const;
virtual long CreatureGeneratorGetNumGeneratedCreatures(CScriptThing const &) const;
virtual bool CreatureGeneratorAreAllCreaturesAlive(CScriptThing const &) const;
virtual void CreatureGeneratorAddTriggerer(CScriptThing const &, CScriptThing const &) const;
virtual void CreatureGeneratorRemoveTriggerer(CScriptThing const &, CScriptThing const &) const;
virtual void SetCreatureGeneratorEnabled(CScriptThing const &, bool) const;
virtual void SetCreatureGeneratorsEnabled(CCharString const &, bool) const;
virtual void SetCreatureGeneratorsEnabledDuringScript(CCharString const &, bool) const;
virtual void SetCreatureGeneratorsCreatureGroupAsEnabled(ECreatureGroup, bool) const;
virtual bool IsCreatureGenerationEnabledForRegion(CCharString const &) const;
virtual bool IsCreatureFlying(CScriptThing const &) const;
virtual void SetTeleporterAsActive(CScriptThing const &, bool) const;
virtual bool IsTeleporterActive(CScriptThing const &) const;
virtual void SetTeleportingAsActive(bool) const;
virtual bool IsTeleportingActive(void) const;
virtual void SetRegionExitAsActive(CScriptThing const &, bool) const;
virtual void SetRegionEntranceAsActive(CScriptThing const &, bool) const;
virtual void SetRegionTextDisplayAsActive(bool) const;
virtual void SetHeroSleepingAsEnabled(bool) const;
virtual bool IsHeroSleepingEnabled(void) const;
virtual void SetExperienceSpendingAsEnabled(bool) const;
virtual void SetMoralityChangingAsEnabled(bool) const;
virtual void SetSummonerDeathExplosionAffectsHero(bool) const;
virtual CScriptThing GetNearestEnabledDiggingSpot(CScriptThing const &) const;
virtual bool IsDiggingSpotEnabled(CScriptThing const &) const;
virtual bool IsDiggingSpotHidden(CScriptThing const &) const;
virtual void SetDiggingSpotAsHidden(CScriptThing const &, bool) const;
virtual bool CheckForCameraMessage(CCharString const &) const;
virtual void WaitForCameraMessage(CCharString const &) const;
virtual void SetThingAsConscious(CScriptThing const &, bool, CCharString const &) const;
virtual void SetFireToThing(CScriptThing const &) const;
virtual void ExtinguishFiresOnThing(CScriptThing const &) const;
virtual bool IsThingOnFire(CScriptThing const &) const;
virtual void AddItemToContainer(CScriptThing const &, CCharString const &) const;
virtual void RemoveItemFromContainer(CScriptThing const &, CCharString const &) const;
virtual void EntitySetDeathContainerAsEnabled(CScriptThing const &, bool) const;
virtual void GetItemDefNamesFromContainer(CScriptThing const &, std::vector<CCharString, std::allocator<CCharString> > &) const;
virtual void SetCreatureBrain(CScriptThing const &, CCharString const &) const;
virtual void EntitySetStategroupEnabled(CScriptThing const &, CCharString const &, bool) const;
virtual void EntitySetAllStategroupsEnabled(CScriptThing const &, bool) const;
virtual void EntitySetCombatEnabled(CScriptThing const &, bool) const;
virtual void EntitySetSleepEnabled(CScriptThing const &, bool) const;
virtual void EntitySetOpinionReactionsEnabled(CScriptThing const &, bool) const;
virtual void EntitySetDeedReactionsEnabled(CScriptThing const &, bool) const;
virtual void DebugGetAllTextEntriesForTargetedThing(std::set<unsigned long, std::less<unsigned long>, std::allocator<unsigned long> > &) const;
virtual void EntitySetThingAsEnemyOfThing(CScriptThing const &, CScriptThing const &) const;
virtual void EntityUnsetThingAsEnemyOfThing(CScriptThing const &, CScriptThing const &) const;
virtual void EntitySetThingAsAllyOfThing(CScriptThing const &, CScriptThing const &) const;
virtual void EntityUnsetThingAsAllyOfThing(CScriptThing const &, CScriptThing const &) const;
virtual void EntitySetInFaction(CScriptThing const &, CCharString const &) const;
virtual void SetFactionAsAlliedToFaction(CCharString const &, CCharString const &) const;
virtual void SetFactionAsNeutralToFaction(CCharString const &, CCharString const &) const;
virtual void SetFactionAsEnemyToFaction(CCharString const &, CCharString const &) const;
virtual bool AreEntitiesEnemies(CScriptThing const &, CScriptThing const &) const;
virtual EOpinionAttitudeType GetNextInOpinionAttitudeGraph(EOpinionAttitudeType) const;
virtual void GetOpinionAttitudeAsString(EOpinionAttitudeType, CCharString &) const;
virtual EOpinionAttitudeType EntityGetOpinionAttitudeToPlayer(CScriptThing const &) const;
virtual void EntityGetOpinionAttitudeToPlayerAsString(CScriptThing const &, CCharString &) const;
virtual float EntityGetOpinionOfPlayer(CScriptThing const &, EOpinion) const;
virtual void EntitySetOpinionReactionMask(CScriptThing const &, long) const;
virtual void EntitySetOpinionReactionMask(CScriptThing const &, CCharString const &) const;
virtual void EntitySetOpinionDeedMask(CScriptThing const &, long) const;
virtual void EntitySetOpinionDeedMask(CScriptThing const &, CCharString const &) const;
virtual void EntitySetOpinionDeedTypeEnabled(CScriptThing const &, EOpinionDeedType, bool) const;
virtual void EntitySetOpinionAttitudeEnabled(CScriptThing const &, EOpinionAttitudeType, bool) const;
virtual void EntitySetOpinionReactionEnabled(CScriptThing const &, EOpinionReactionType, bool) const;
virtual void EntitySetPersonalityOverride(CScriptThing const &, CCharString const &) const;
virtual void EntitySetPersonalityOverride(CScriptThing const &, long) const;
virtual void EntityClearPersonalityOverride(CScriptThing const &) const;
virtual void EntitySetAsOpinionSource(CScriptThing const &, CCharString const &) const;
virtual void EntitySetAsOpinionSource(CScriptThing const &, long) const;
virtual void EntityUnsetAsOpinionSource(CScriptThing const &, bool) const;
virtual void OpinionSourceSetAsExclusive(CScriptThing const &, bool) const;
virtual void OpinionSourceSetAsAttentionGrabbing(CScriptThing const &, bool) const;
virtual void EntityPostOpinionDeedToAll(CScriptThing const &, EOpinionDeedType) const;
virtual void EntityPostOpinionDeedToRecipient(CScriptThing const &, EOpinionDeedType, CScriptThing const &) const;
virtual void EntityPostOpinionDeedToRecipientVillage(CScriptThing const &, EOpinionDeedType, CScriptThing const &) const;
virtual long EntityPostOpinionDeedKeepSearchingForWitnesses(CScriptThing const &, EOpinionDeedType, CScriptThing const &) const;
virtual void RemoveOpinionDeedStillSearchingForWitnesses(CScriptThing const &, long) const;
virtual bool IsDeedWitnessed(long) const;
virtual bool CanThingBe_Seen_ByOtherThing(CScriptThing const &, CScriptThing const &) const;
virtual bool CanThingBe_NearlySeen_ByOtherThing(CScriptThing const &, CScriptThing const &) const;
virtual bool CanThingBe_Smelled_ByOtherThing(CScriptThing const &, CScriptThing const &) const;
virtual bool CanThingBe_Heard_ByOtherThing(CScriptThing const &, CScriptThing const &) const;
virtual bool IsThingAwareOfOtherThingInAnyWay(CScriptThing const &, CScriptThing const &) const;
virtual void EntitySetAsAwareOfThing(CScriptThing const &, CScriptThing const &) const;
virtual void EntitySetSoundRadius(CScriptThing const &, float) const;
virtual void EntitySetSmellRadius(CScriptThing const &, float) const;
virtual void EntitySetSightRadius(CScriptThing const &, float) const;
virtual void EntitySetExtendedSightRadius(CScriptThing const &, float) const;
virtual void EntitySetGiveUpChaseRadius(CScriptThing const &, float) const;
virtual float EntityGetHearingRadius(CScriptThing const &) const;
virtual bool ManuallyTriggerTrap(CScriptThing const &) const;
virtual bool ManuallyResetTrap(CScriptThing const &) const;
virtual void SetTimeOfDay(float) const;
virtual long GetTimeOfDay(void) const;
virtual void SetTimeAsStopped(bool, long &) const;
virtual void FastForwardTimeTo(float, float) const;
virtual bool IsTimeOfDayBetween(long, long) const;
virtual long GetDayOfWeek(void) const;
virtual long GetDayCount(void) const;
virtual long GetWorldFrame(void) const;
virtual long GetConstantFPS(void) const;
virtual CCharString GetActiveQuestName(void) const;
virtual void TransitionToTheme(CCharString const &, float) const;
virtual void ResetToDefaultTheme(float) const;
virtual void TransitionToThemeAllInternals(CCharString const &, float) const;
virtual void ResetToDefaultThemeAllInternals(float) const;
virtual void TransitionToThemeExternals(CCharString const &, float) const;
virtual void ResetToDefaultThemeExternals(float) const;
virtual void SetEnvironmentThemeWeightAllChannels(CCharString const &, float) const;
virtual void SetEnvironmentThemeWeightAllInternals(CCharString const &, float) const;
virtual void SetEnvironmentThemeWeightExternals(CCharString const &, float) const;
virtual void SetSoundThemesAsEnabledForRegion(CCharString const &, bool) const;
virtual void SetAllSoundsAsMuted(bool) const;
virtual void * RadialBlurFadeTo(float, C3DVector, float, C3DVector, float, float, float) const;
virtual void * RadialBlurFadeTo(float, float, float, float, float, float, float) const;
virtual void RadialBlurFadeOut(float, void *) const;
virtual bool IsRadialBlurFadeActive(void) const;
virtual void CancelRadialBlurFade(void) const;
virtual void RadialBlurSetCenterWorldPos(void *, C3DVector const &) const;
virtual void * DisplacementMonochromeEffectColourFadeTo(float, CRGBFloatColour const &) const;
virtual void DisplacementMonochromeEffectColourFadeOut(float, void *) const;
virtual void * ScreenFilterFadeTo(float, float, float, float, float, CRGBFloatColour const &, std::vector<CScreenFilterSThingByPass, std::allocator<CScreenFilterSThingByPass> > const &) const;
virtual void ScreenFilterFadeOut(float, void *) const;
virtual void SetThingAndCarriedItemsNotAffectedByScreenFilter(CScriptThing &, void *) const;
virtual void UnSetThingAndCarriedItemsNotAffectedByScreenFilter(CScriptThing &) const;
virtual bool IsGiftRomantic(CCharString const &) const;
virtual bool IsGiftFriendly(CCharString const &) const;
virtual bool IsGiftOffensive(CCharString const &) const;
virtual bool IsThingABed(CScriptThing const &) const;
virtual bool IsThingAChest(CScriptThing const &) const;
virtual bool IsThingADoor(CScriptThing const &) const;
virtual bool IsThingSmashable(CScriptThing const &) const;
virtual bool IsThingSearchable(CScriptThing const &) const;
virtual void ApplyScriptBrush(CCharString const &) const;
virtual void EnableDecals(bool) const;
virtual unsigned long PlayCriteriaSoundOnThing(CScriptThing const &, CCharString const &) const;
virtual unsigned long PlaySoundOnThing(CScriptThing const &, CCharString const &) const;
virtual unsigned long PlaySoundAtPos(C3DVector const &, CCharString const &) const;
virtual unsigned long Play2DSound(CCharString const &) const;
virtual bool IsSoundPlaying(unsigned long) const;
virtual void EnableSounds(bool) const;
virtual void StopSound(unsigned long) const;
virtual void OverrideMusic(EMusicSetType, bool, bool) const;
virtual void StopOverrideMusic(bool) const;
virtual void CacheMusicSet(EMusicSetType) const;
virtual void EnableDangerMusic(bool) const;
virtual bool IsDangerMusicEnabled(void) const;
virtual void StartCountdownTimer(float) const;
virtual float GetCountdownTimer(void) const;
virtual void AutoSaveCheckPoint(void) const;
virtual void AutoSaveQuestStart(void) const;
virtual void AutoSave(void) const;
virtual void SetSavingAsEnabled(bool) const;
virtual bool IsSavingEnabled(void) const;
virtual void SetSaveGameMarkerPos(C3DVector const &) const;
virtual void ResetToFrontEnd(void) const;
virtual void SetGuildSealRecallLocation(C3DVector const &, float) const;
virtual C3DVector GetGuildSealRecallPos(void) const;
virtual float GetGuildSealRecallAngleXY(void) const;
virtual void SetReadableObjectText(CScriptThing const &, CWideString const &) const;
virtual void SetReadableObjectTextTag(CScriptThing const &, CCharString const &) const;
virtual CWideString GetFormattedString(CCharString const &, std::vector<CWideString, std::allocator<CWideString> > const &) const;
virtual CWideString GetTextString(CCharString const &) const;
virtual void AddRumourCategory(CCharString const &) const;
virtual void AddNewRumourToCategory(CCharString const &, CCharString const &) const;
virtual void RemoveRumourCategory(CCharString const &) const;
virtual void SetCategoryActivity(CCharString const &, bool) const;
virtual void AddGossipVillage(CCharString const &, CCharString const &) const;
virtual void AddGossipFactionToCategory(CCharString const &, CCharString const &) const;
virtual void SetIsGossipForPlayer(CCharString const &, bool) const;
virtual void SetIsGossipForPlayer(CCharString, bool);
virtual void UpdateOnlineScore_Archery(float) const;
virtual void UpdateOnlineScore_ChickenKick(float) const;
virtual void UpdateOnlineScore_ChapelOrTemple(float) const;
virtual void UpdateOnlineScore_FishingCompo(float) const;
virtual void UpdateScore_FishingCompetition(float) const;
virtual float GetBestTimePairs(void) const;
virtual float GetBestTimeSorting(void) const;
virtual long GetBestScoreBlackjack(void) const;
virtual long GetBestScoreCoinGolfOakVale(void) const;
virtual long GetBestScoreCoinGolfSnowSpire(void) const;
virtual long GetBestScoreShoveHaPenny(void) const;
virtual float GetBestTimeGuessTheAddition(void) const;
virtual bool IsHeroInTavernGame(void) const;
virtual long GetNumHousesOwned(void) const;
virtual void StartSneaking(void) const;
virtual long GetStealDuration(CScriptThing const &) const;
virtual void SetUseableByHero(CScriptThing const &, bool) const;
virtual void SetOwnedByHero(CScriptThing const &, bool) const;
virtual void SetTavernTableAvailableForUse(CScriptThing const &, bool) const;
virtual void SetIsThingTurncoatable(CScriptThing const &, bool) const;
virtual void SetIsThingForcePushable(CScriptThing const &, bool) const;
virtual void SetIsThingLightningable(CScriptThing const &, bool) const;
virtual void SetIsThingEpicSpellable(CScriptThing const &, bool) const;
virtual bool IsThingTurncoated(CScriptThing const &) const;
virtual void AddCreatureScriptedMode(CScriptThing const &, CCharString const &) const;
virtual void RemoveCreatureScriptedMode(CScriptThing const &) const;
virtual void ForceShipsVisible(void) const;
virtual bool GetSleepingPositionAndOrientationFromBed(CScriptThing const &, CScriptThing const &, C3DVector &, C3DVector &);
virtual void SetBedAvailability(CScriptThing const &, bool);
virtual void RepopulateVillage(CScriptThing const &) const;
virtual void SmashAllWindowsWithinRadiusOfPoint(C3DVector const &, float);
virtual CScriptThing SetResidency(CScriptThing const &, bool);
virtual void SetThankingPhrase(CScriptThing, unsigned long);
virtual unsigned long GetThankingPhrase(CScriptThing);
virtual void ResetThankingPhrase(CScriptThing);
virtual void SetIgnoringPhrase(CScriptThing, unsigned long);
virtual unsigned long GetIgnoringPhrase(CScriptThing);
virtual void ResetIgnoringPhrase(CScriptThing);
virtual void SetWanderCentrePoint(CScriptThing, C3DVector);
virtual C3DVector GetWanderCentrePoint(CScriptThing);
virtual void ResetWanderCentrePoint(CScriptThing);
virtual void SetWanderMinDistance(CScriptThing, float);
virtual float GetWanderMinDistance(CScriptThing);
virtual void ResetWanderMinDistance(CScriptThing);
virtual void SetWanderMaxDistance(CScriptThing, float);
virtual float GetWanderMaxDistance(CScriptThing);
virtual void ResetWanderMaxDistance(CScriptThing);
virtual void SetGossipCounter(CScriptThing, long);
virtual long GetGossipCounter(CScriptThing);
virtual void ResetGossipCounter(CScriptThing);
virtual void SetMaxGossipPhrase(CScriptThing, long);
virtual long GetMaxGossipPhrase(CScriptThing);
virtual void ResetMaxGossipPhrase(CScriptThing);
virtual void SetWarningPhrase(CScriptThing, unsigned long);
virtual unsigned long GetWarningPhrase(CScriptThing);
virtual void ResetWarningPhrase(CScriptThing);
virtual void SetBeerRequestPhrase(CScriptThing, unsigned long);
virtual unsigned long GetBeerRequestPhrase(CScriptThing);
virtual void ResetBeerRequestPhrase(CScriptThing);
virtual void SetScriptingStateGroup(CScriptThing, EScriptingStateGroups);
virtual EScriptingStateGroups GetScriptingStateGroup(CScriptThing);
virtual void ResetScriptingStateGroup(CScriptThing);
virtual void SetMaxHeroReactionDistance(CScriptThing, float);
virtual float GetMaxHeroReactionDistance(CScriptThing);
virtual void ResetMaxHeroReactionDistance(CScriptThing);
virtual void SetActionFrequency(CScriptThing, long);
virtual long GetActionFrequency(CScriptThing);
virtual void ResetActionFrequency(CScriptThing);
virtual void SetActionFrequencyVariation(CScriptThing, float);
virtual float GetActionFrequencyVariation(CScriptThing);
virtual void ResetActionFrequencyVariation(CScriptThing);
virtual void SetAction(CScriptThing, CCharString);
virtual CCharString GetAction(CScriptThing);
virtual void ResetAction(CScriptThing);
virtual void SetFaceHeroForAction(CScriptThing, bool);
virtual bool GetFaceHeroForAction(CScriptThing);
virtual void ResetFaceHeroForAction(CScriptThing);
virtual void SetTargetName(CScriptThing, CCharString);
virtual CCharString GetTargetName(CScriptThing);
virtual void ResetTargetName(CScriptThing);
virtual void SetFollowDistance(CScriptThing, float);
virtual float GetFollowDistance(CScriptThing);
virtual void ResetFollowDistance(CScriptThing);
virtual void SetAttackHeroOnSight(CScriptThing, bool);
virtual bool GetAttackHeroOnSight(CScriptThing);
virtual void ResetAttackHeroOnSight(CScriptThing);
virtual void SetTimeToSpendHarassingHero(CScriptThing, long);
virtual long GetTimeToSpendHarassingHero(CScriptThing);
virtual void ResetTimeToSpendHarassingHero(CScriptThing);
virtual void SetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing, float);
virtual float GetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing);
virtual void ResetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing);
virtual void SetCombatNearbyBreakOffRange(CScriptThing, float);
virtual float GetCombatNearbyBreakOffRange(CScriptThing);
virtual void ResetCombatNearbyBreakOffRange(CScriptThing);
virtual void SetStealStealableItems(CScriptThing, bool);
virtual bool GetStealStealableItems(CScriptThing);
virtual void ResetStealStealableItems(CScriptThing);
virtual void SetRecoverStealableItems(CScriptThing, bool);
virtual bool GetRecoverStealableItems(CScriptThing);
virtual void ResetRecoverStealableItems(CScriptThing);
virtual void SetTakeStealableItemToRandomDestination(CScriptThing, bool);
virtual bool GetTakeStealableItemToRandomDestination(CScriptThing);
virtual void ResetTakeStealableItemToRandomDestination(CScriptThing);
virtual void SetKillSelfAndStealableItemAfterReachingDestination(CScriptThing, bool);
virtual bool GetKillSelfAndStealableItemAfterReachingDestination(CScriptThing);
virtual void ResetKillSelfAndStealableItemAfterReachingDestination(CScriptThing);
virtual void SetAllowedToFollow(CScriptThing, bool);
virtual bool GetAllowedToFollow(CScriptThing);
virtual void ResetAllowedToFollow(CScriptThing);
virtual void SetTableName(CScriptThing, CCharString);
virtual CCharString GetTableName(CScriptThing);
virtual void ResetTableName(CScriptThing);
virtual void SetSeatName(CScriptThing, CCharString);
virtual CCharString GetSeatName(CScriptThing);
virtual void ResetSeatName(CScriptThing);
virtual void SetDisableHeadLooking(CScriptThing, bool);
virtual bool GetDisableHeadLooking(CScriptThing);
virtual void ResetDisableHeadLooking(CScriptThing);
virtual void SetIsPushableByHero(CScriptThing, bool);
};
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
struct CBaseObjectDtor {
 void* IntelligentPointer;
 virtual ~CBaseObjectDtor();
};
struct CScriptGameResourceObjectBaseDtor : CBaseObjectDtor {
 FABLE_FORCEINLINE virtual ~CScriptGameResourceObjectBaseDtor() { }
};
class CScriptGameResourceObjectScriptedThingBase : public CBaseObject { public:
 struct Words {
  void* Data; CCPPointerInfo* Info;
  FABLE_FORCEINLINE void Release()
  {
   if (Info) {
    --Info->RefCount;
    if (Info->RefCount == 0) {
     Info->DeleteFunc(Info->Data);
     delete Info;
    }
   }
  }
 } PImp;
 CScriptGameResourceObjectScriptedThingBase() { PImp.Data = 0; PImp.Info = 0; }
 virtual void s001();
 bool IsValid() const;
 void Release();
 void MoveToThing(const CScriptThing& thing, float distance, long moveType, bool a, bool b, bool c, bool d);
 void Destroy();
 FABLE_FORCEINLINE void DestroyInline()
 {
  PImp.Release(); PImp.Data = 0; PImp.Info = 0;
  reinterpret_cast<CScriptGameResourceObjectBaseDtor*>(this)->CScriptGameResourceObjectBaseDtor::~CScriptGameResourceObjectBaseDtor();
 }
};
extern CGameScriptInterfaceBase* pDSTGame;
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);
class CCounter { public:
 long RelevantWorldFrame;
 CCounter() : RelevantWorldFrame(pDSTGame->GetWorldFrame()) { }
 bool operator>(float seconds) const;
 CCounter& operator=(float seconds);
};
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"
struct CQ_HobbeCaveScript {
 unsigned char BaseState[0x6b];
 bool HobbesCloseby;
 bool MakeBanditComment(const CCharString& line, const CScriptThing& bandit);
};
class CEntityScriptBase
{
public:
    bool IsActiveThreadTerminating() const;
    void SetPredicate(const NScript::CPredicateBase&);
};
struct CJamesCommentMarkerAdv : public CEntityScriptBase {
 void* VTable; GameCalls* Game; CScriptThing Me;
 CQ_HobbeCaveScript* ParentClass;
 void* PMasterData;
 void Main();
};
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
static int g_strings = 0;
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = text; }
CCharString::~CCharString() { --g_strings; }
static const char* Text(const CCharString& s) { return *(const char* const*)&s; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
void operator delete(void* p) { std::free(p); }
const CCharString& CScriptThing::GetName() const { Unexpected(__LINE__); return *(const CCharString*)0; }
CCharString CScriptThing::GetDefName() const { Unexpected(__LINE__); return GetDefName(); }
CCharString CScriptThing::GetDataString() const { Unexpected(__LINE__); return GetDataString(); }
void CScriptThing::SetDataString(const CCharString& a0) STUB
C3DVector CScriptThing::GetFocalPos() const { Unexpected(__LINE__); return GetFocalPos(); }
const C3DVector& CScriptThing::GetPos() const { Unexpected(__LINE__); return *(const C3DVector*)0; }
C3DVector CScriptThing::GetHomePos() const { Unexpected(__LINE__); return GetHomePos(); }
CCharString CScriptThing::GetCurrentMapName() const { Unexpected(__LINE__); return GetCurrentMapName(); }
CCharString CScriptThing::GetHomeMapName() const { Unexpected(__LINE__); return GetHomeMapName(); }
float CScriptThing::GetAngleXY() const STUBR(0)
CThing* CScriptThing::GetPThing() const STUBR(0)
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { Unexpected(__LINE__); return GetPThingUniqueID(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { Unexpected(__LINE__); return GetCurrentStateGroupType(); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { Unexpected(__LINE__); return GetCurrentScriptPriority(); }
bool CScriptThing::IsSneaking() const STUBR(0)
bool CScriptThing::IsAwareOfHero() const STUBR(0)
bool CScriptThing::MsgIsTriggeredBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsKilledBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoKilledMe() const { Unexpected(__LINE__); return MsgWhoKilledMe(); }
bool CScriptThing::MsgIsUsedBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString& a0, const CCharString& a1) const STUBR(0)
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString& a0, float& a1) const STUBR(0)
CScriptThing CScriptThing::MsgWhoHitMe() const { Unexpected(__LINE__); return MsgWhoHitMe(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { Unexpected(__LINE__); return MsgWhoTalkedToMe(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { Unexpected(__LINE__); return MsgWhoExpressedToMe(); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const STUBR(0)
bool CScriptThing::MsgIsKnockedOutBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { Unexpected(__LINE__); return MsgWhoKnockedMeOut(); }
bool CScriptThing::MsgReceivedMoney(long& a0) const STUBR(0)
bool CScriptThing::MsgIsPresentedWithItem(CCharString& a0) const STUBR(0)
bool CScriptThing::MsgReceivedInventoryItem() const STUBR(0)
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility a0) const STUBR(0)
bool CScriptThing::MsgPerformedAnySpecialAbility() const STUBR(0)
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const STUBR(0)
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const STUBR(0)
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a0, const CCharString& a1) const STUBR(0)
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgOpenedChest() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const STUBR(0)
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const STUBR(0)
bool CScriptThing::MsgHitFriendWithRangedWeapon() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithBareHands() const STUBR(0)
bool CScriptThing::MsgHitFriendWithBareHands() const STUBR(0)
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const STUBR(0)
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const STUBR(0)
bool CScriptThing::MsgTalkedToAnyone() const STUBR(0)
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >& a0) const STUBR(0)
bool CScriptThing::MsgPerformedFlourish() const STUBR(0)
bool CScriptThing::MsgPerformedSuccessfulFlourish() const STUBR(0)
bool CScriptThing::MsgOnMoralityChanged(long& a0) const STUBR(0)
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsKicked() const STUBR(0)
bool CScriptThing::IsUnconscious() const STUBR(0)
bool CScriptThing::IsUsable() const STUBR(0)
bool CScriptThing::IsBeingCarriedBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::IsOpenDoor() const STUBR(0)
bool CScriptThing::IsSummonedCreature() const STUBR(0)
void CScriptThing::SetAsUsable(bool a0) STUB
void CScriptThing::SetFriendsWithEverythingFlag(bool a0) STUB
bool CScriptThing::GetActivationTriggerStatus() const STUBR(0)
void CScriptThing::SetActivationTriggerStatus(bool a0) STUB
void CScriptThing::SetToKillOnLevelUnload(bool a0) STUB
void CScriptThing::UpdateThingAttachment() STUB
void CScriptThing::IncrementScriptCounter() STUB
void CScriptThing::DecrementScriptCounter() STUB
long CScriptThing::GetScriptCounter() STUBR(0)
bool CScriptThing::IsDead() const STUBR(0)
bool CScriptThing::IsNull() const STUBR(0)
bool CScriptThing::IsEqualTo(const CScriptThing& a0) const STUBR(0)

bool NScript::CIsThingAlive::operator()() const STUBR(false)
NScript::CPredicateBase* NScript::CIsThingAlive::Clone() const STUBR(0)
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots }; CGameScriptInterfaceBase* pDSTGame = (CGameScriptInterfaceBase*)g_game;
// The script objects: James, the nymph and the marker; every handle of James or the nymph has a share in their owner count
static long g_james[2], g_nymph[2]; static void* g_thingSlots[90]; static void* g_jamesImpl[1]; static void* g_nymphImpl[1]; static bool g_nymphAlive;
static bool __fastcall IsAlive(void* self, int) { CHECK(((void**)self)[1] == g_nymphImpl); return g_nymphAlive; }
CScriptThing::CScriptThing(const CScriptThing& other) : PImp(other.PImp) { }
CScriptThing::~CScriptThing() { }                                      // the counted pointer gives its share back
static bool IsJames(const CScriptThing& t) { return ((void* const*)&t)[1] == g_jamesImpl; }
static void* __fastcall GetThing(void* self, int, void** out, const CCharString& name)
{
    CHECK(self == g_game); bool james = !std::strcmp(Text(name), "James"); CHECK(james || !std::strcmp(Text(name), "Nymph"));
    long* owners = james ? g_james : g_nymph; ++*owners; out[0] = g_thingSlots; out[1] = james ? (void*)g_jamesImpl : (void*)g_nymphImpl; out[2] = owners; return out;
}
static long g_now; static int g_stopAt, g_removedAt, g_comments, g_refused, g_predicates, g_restarts, g_pulledBack; static bool g_away[64], g_refuse;
static void* g_entity[8]; static void* g_meSlots[90]; static unsigned char g_script[0x100];
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); ++g_now; }
static long __fastcall GetWorldFrame(void* self, int) { CHECK(self == g_game); return g_now; }
static void __fastcall RemoveThing(void* self, int, const CScriptThing& thing, int a, int b) { CHECK(self == g_game && (const void*)&thing == (void*)((char*)g_entity + 8) && (a & 0xff) == 0 && (b & 0xff) == 1 && g_removedAt < 0); g_removedAt = g_now - 1; }
static void* __fastcall GetDataString(void* self, int, void** out) { CHECK(self == (void*)((char*)g_entity + 8)); ++g_strings; *(const char**)out = "LINE"; return out; }
bool CEntityScriptBase::IsActiveThreadTerminating() const { CHECK((void*)this == g_entity); return g_now >= g_stopAt; }
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& p) { ++g_predicates; CHECK((void*)this == g_entity && IsJames(((const NScript::CIsThingAlive&)p).Thing)); }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance) { CHECK((const void*)&a == (void*)((char*)g_entity + 8) && IsJames(b) && distance == 12.0f); return !g_away[g_now - 1]; }
// One frame of the clock is one second
bool CCounter::operator>(float seconds) const { return (float)(g_now - RelevantWorldFrame) > seconds; }
CCounter& CCounter::operator=(float seconds) { if (seconds == 0.0f) ++g_restarts; else { ++g_pulledBack; CHECK(seconds == 2.0f); } RelevantWorldFrame = g_now - (long)seconds; return *this; }
bool CQ_HobbeCaveScript::MakeBanditComment(const CCharString& line, const CScriptThing& bandit) { CHECK((void*)this == g_script && !std::strcmp(Text(line), "LINE") && IsJames(bandit)); if (g_refuse) { ++g_refused; return false; } ++g_comments; return true; }
CDefPointer<const CScriptDef> pGlobalScriptDef;
static unsigned char g_def[0x1000];
static int Run(bool hobbes, bool refuse, bool nymph, int stopAt)
{
    g_now = 0; g_stopAt = stopAt; g_removedAt = -1; g_comments = g_refused = g_predicates = g_restarts = g_pulledBack = g_strings = 0; g_refuse = refuse; g_nymphAlive = nymph; g_james[0] = g_nymph[0] = 1;
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_script, 0, sizeof(g_script)); g_script[0x6b] = hobbes; CJamesCommentMarkerAdv* marker = (CJamesCommentMarkerAdv*)g_entity;
    marker->Game = (GameCalls*)g_game; *(void**)&marker->Me = g_meSlots; marker->ParentClass = (CQ_HobbeCaveScript*)g_script;
    marker->Main();
    CHECK(g_predicates == 1 && g_strings == 0 && g_james[0] == 1 && g_nymph[0] == 1);             // every handle and string is given back
    return g_removedAt;
}
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; for (int j = 0; j < 90; ++j) g_thingSlots[j] = g_meSlots[j] = (void*)Never;
    g_slots[7] = (void*)NewScriptFrame; g_slots[72] = (void*)GetThing; g_slots[108] = (void*)RemoveThing; g_slots[653] = (void*)GetWorldFrame; g_thingSlots[75] = (void*)IsAlive; g_meSlots[3] = (void*)GetDataString;
    *(void**)&pGlobalScriptDef = g_def; CScriptDef* def = (CScriptDef*)g_def; def->HC_BanditTimeBeforeComment = 3; def->HC_BanditCloseToMarkerDistance = 12;
    CHECK(Run(false, false, false, 60) == 4 && g_comments == 1 && g_restarts == 0 && g_now == 5);      // near all the time: when more than 3 seconds have passed
    g_away[2] = true; CHECK(Run(false, false, false, 60) == 6 && g_comments == 1 && g_restarts == 1); g_away[2] = false;      // away in frame 2: again from there
    CHECK(Run(false, true, false, 20) == -1 && g_comments == 0 && g_refused == g_pulledBack && g_refused == 8 && g_now == 20);      // refused: again two seconds later
    CHECK(Run(true, false, false, 20) == -1 && g_comments == 0 && g_refused == 0 && g_restarts == 19);      // hobbes near: the counter starts again every frame
    CHECK(Run(false, false, true, 20) == -1 && g_comments == 0 && g_pulledBack == 8);      // the nymph is alive: no comment
    for (int stop = 1; stop <= 5; ++stop) { int at = Run(false, false, false, stop); CHECK(at == -1 && g_now == stop && g_comments == 0); }      // stopped in every frame
    CHECK(Run(false, false, false, 6) == 4);
    *(void**)&pGlobalScriptDef = 0;
    std::printf(g_failed ? "00d90b30_TEST FAIL\n" : "00d90b30_TEST PASS\n");
    return g_failed;
}
