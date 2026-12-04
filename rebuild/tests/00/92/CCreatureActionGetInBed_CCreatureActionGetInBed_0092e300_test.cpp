#define FABLE_TEST_CREATURE_ACTION_LIFETIME
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_GETINBED
#define FABLE_CREATURE_BED_COPY_OWNER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_NOTEQUAL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMFILTER
#define FABLE_RETAIL_CTHINGCREATUREBASE_BEDSLEEP
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SLEEPTIMES
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOBED
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSLEEP
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTION_GETINBED
#define FABLE_RETAIL_CCREATUREACTION_GETOUTOFBED
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCSLEEP
#define FABLE_RETAIL_CTCSLEEP_READY
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_ISTIMEBETWEEN
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CAIStateGroupBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CDefString.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_GetInBed.h"
#include "engine/CCreatureAction_GetOutOfBed.h"
#include "engine/CCombatActionBase.h"
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CCreatureAction_UnsheatheWeapons.h"
#include "engine/CCreatureAction_SheatheWeapons.h"
#include "engine/CTCSleep.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CGameTimeManager.h"
#include "engine/CBedDef.h"
#include "engine/CTCBed.h"
#include "engine/CAIStateGroup_MinionSleep.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIBrain.h"
#include "engine/CDefPointer.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimFilterAnyGroup.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CThingBuilding.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/ThingAlive.h"


#include "engine/CCreatureAction_GetInBed.h"
#include "engine/CAnimationEntry.h"
#include "engine/CSoundPair.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


// The creature and bed are passed through two observed service boundaries by identity.
static CThingCreatureBase* expectedCreature;
static CThing* expectedBed;
static const CAnimationEntry* expectedAnimation;
static long expectedGroup;
static unsigned baseCalls, handleSets, tableReads;
static CBaseObject* boundBed;
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const CCharString& x) : PStringData(x.PStringData) {}
CCharString::~CCharString() {}
CWideString::CWideString() {}
CWideString::~CWideString() {}
CDefStringTable GDefStringTable;
CCharString CDefStringTable::GetString(long pos) const {
    if (this != &GDefStringTable || pos != expectedGroup) abort();
    ++tableReads;
    return CCharString();
}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::CBaseObject(const CBaseObject&) : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase& x) : CBaseObject(x) { abort(); }
CCreatureActionBase::CCreatureActionBase(CThingCreatureBase& creature, float speed, float blend,
        const CAnimationEntry& anim, const CSoundPair& sound, long a, long b) {
    if (&creature != expectedCreature || &anim != expectedAnimation || speed != -1.0f || blend != 0.0f ||
        sound.FirstSound != 0 || sound.LastSound != 0 || a != 0 || b != 1) abort();
    ++baseCalls;
}
CCreatureActionBase::~CCreatureActionBase() {}
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return boundBed; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) {
    if (static_cast<void*>(item) != static_cast<void*>(expectedBed)) abort();
    boundBed = item;
    ++handleSets;
}
void CCreatureAction_GetInBed::PerformAction() {abort();}
unsigned long CCreatureAction_GetInBed::GetAnimExtraFlags() const {abort();}
bool CCreatureAction_GetInBed::IsUsingAnimationMovement() const {abort();}
void CCreatureActionBase::EditUpdate(float) {abort();}
void CCreatureActionBase::FinishAction() {abort();}
bool CCreatureActionBase::IsPlayingAnimation() const {abort();}
long CCreatureActionBase::GetAnimDelayTime() const {abort();}
long CCreatureActionBase::GetAnimationIndex() const {abort();}
long CCreatureActionBase::GetAnimationTransitionInTime() const {abort();}
long CCreatureActionBase::GetAnimationTransitionOutTime() const {abort();}
unsigned long CCreatureActionBase::GetAnimExtraFlags() const {abort();}
void CCreatureActionBase::Initialise() {abort();}
bool CCreatureActionBase::IsStrikeEvent(long) const {abort();}
bool CCreatureActionBase::IsStrikeEventActive() const {abort();}
bool CCreatureActionBase::IsStrikeAction() const {abort();}
bool CCreatureActionBase::IsPartOfComboChain() const {abort();}
bool CCreatureActionBase::IsStrikeEventFinishedBeingActive() const {abort();}
bool CCreatureActionBase::IsVitalStrike() const {abort();}
bool CCreatureActionBase::IsKnockdownStrike() const {abort();}
bool CCreatureActionBase::IsBlockCounter() const {abort();}
bool CCreatureActionBase::IsMeleeFlourish() const {abort();}
bool CCreatureActionBase::IsActionWithStrikeEventHelperName() const {abort();}
CCharString CCreatureActionBase::GetStrikeEventHelperName() const {abort();}
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const {abort();}
void CCreatureActionBase::OnFrameUpdate(float) {abort();}
bool CCreatureActionBase::IsQueuable() const {abort();}
bool CCreatureActionBase::IsActionReadyForInterruption() const {abort();}
bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(const C3DVector &) const {abort();}
bool CCreatureActionBase::IsBlockable() const {abort();}
bool CCreatureActionBase::IsAffectedByHaste() const {abort();}
bool CCreatureActionBase::IsAffectedByHeroStats() const {abort();}
bool CCreatureActionBase::IsPhysicsPushableByHero() const {abort();}
bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance() const {abort();}
bool CCreatureActionBase::IsAlwaysUseAnimationMovement() const {abort();}
bool CCreatureActionBase::IsClearingMovementVector() const {abort();}
bool CCreatureActionBase::IsToHaveEmptyHands() const {abort();}
bool CCreatureActionBase::IsToReplaceItemIfRemoved() const {abort();}
bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const {abort();}
bool CCreatureActionBase::IsPreventingQuickAccessItemUsage() const {abort();}
void CCreatureActionBase::SetHitter(const CThing &) {abort();}
void CCreatureActionBase::SetHitDirection(C3DVector) {abort();}
void CCreatureActionBase::SetHitPosition(C3DVector) {abort();}
CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &) const {abort();}
float CCreatureActionBase::GetTotalTimeSeconds() const {abort();}
bool CCreatureActionBase::IsToEvadeAllHits() const {abort();}
bool CCreatureActionBase::IsToCauseRecoil() const {abort();}
bool CCreatureActionBase::IsAbleToBeAttacked() const {abort();}
bool CCreatureActionBase::IsPlayHitResponse() const {abort();}
bool CCreatureActionBase::IsPreventingNormalMovement() const {abort();}
bool CCreatureActionBase::IsPreventingLookTurning() const {abort();}
void CCreatureActionBase::OnBlowBlocked(bool) {abort();}
void CCreatureActionBase::OnFollowUpActionFailedToAdd() {abort();}
void CCreatureActionBase::UpdateActionRunningTime() {abort();}
bool CCreatureActionBase::IsDecapitatingAttack() const {abort();}
bool CCreatureActionBase::PreventSneaking() const {abort();}
void CCreatureActionBase::FrameUpdate() {abort();}
bool CCreatureActionBase::IsUsingAnimationMovement() const {abort();}
bool CCreatureActionBase::IsUsingForcedMovement() const {abort();}
bool CCreatureActionBase::IsMovementUsingPhysics() const {abort();}
void CCreatureActionBase::UpdateActionMoveToPos() {abort();}
void CCreatureActionBase::InitialiseActionMovement() {abort();}
float CCreatureActionBase::GetFrameUpdateTime() const {abort();}
float CCreatureActionBase::GetActionSpeedParameter() const {abort();}
float CCreatureActionBase::GetActionStartRunningTimeSeconds() const {abort();}
bool CCreatureActionBase::OverrideFaceWithDefault() const {abort();}
bool CCreatureActionBase::AllowsCombinationAnims() const {abort();}
bool CCreatureActionBase::CanAnimationTransitionOut() const {abort();}
void CCreatureActionBase::OnAnimationLoaded() {abort();}
bool CCreatureActionBase::WaitForMeshToLoad() const {abort();}


// Update shares the source object's ordinary text section. Its services must remain idle in this constructor fixture.
long CMainGameComponent::ConstantFPS = 30;
CAnimFilterBase* CAnimFilterAnyGroup::Clone() const { abort(); }
bool CAnimFilterAnyGroup::operator()(const CAnimationEntry&) const { abort(); }
bool CGameTimeManager::IsTimeBetween(long, long) const { abort(); }
void CThingAICreature::GetSleepTimes(long&, long&) const { abort(); }
CWorld& CAIStateGroupBase::GetWorld() const { abort(); }
const CWorld& CAIStateGroupBase::PeekWorld() const { abort(); }
void CAIStateGroupBase::Terminate() { abort(); }
bool CAIStateGroup_GoToBed::FindFreeBed(bool) { abort(); }
bool CAIStateGroup_GoToBed::FindFreeBanditBed() { abort(); }
bool CAIStateGroup_GoToBed::IsHeroTrespassingPerceived() const { abort(); }
EAIActionReturn CAIStateGroupBase::AIAction_DoNothing() { abort(); }
EAIActionReturn CAIStateGroupBase::AIAction_PerformActionAndWait(const CCreatureActionBase&, bool) { abort(); }
long __fastcall CWorld::GetFrame() { abort(); }
CCreatureActionBase::CCreatureActionBase() { abort(); }
CCombatActionBase::~CCombatActionBase() { abort(); }
CCreatureAction_UnsheatheWeapons::CCreatureAction_UnsheatheWeapons(CThingCreatureBase&) { abort(); }
CCreatureAction_SheatheWeapons::CCreatureAction_SheatheWeapons(CThingCreatureBase&) { abort(); }
CCreatureAction_GetOutOfBed::CCreatureAction_GetOutOfBed(CThingCreatureBase&, CThing&, const CCharString&) { abort(); }
void CTCBed::StartGetOutOfBedAnimation(long) { abort(); }
bool CDefString::operator!=(const char*) const { abort(); }
void CTCCreatureNavigation::InterruptNavigation() { abort(); }
void CTCCreatureModeManager::RemoveMode(unsigned long) { abort(); }
void CThingCreatureBase::SheatheAllWeapons() { abort(); }
bool __fastcall CTCCarrying::IsThingCarryingWeapon(const CThing&) { abort(); }
bool CTCSleep::GetFastTrack() { abort(); }
const CAnimationEntry& CThingCreatureBase::GetRandomAnimFromNameWithFilter(const CCharString&, const CAnimFilterBase&) const { abort(); }
CCharString::CCharString(const char*, long) { abort(); }
CCharString __fastcall operator+(const CCharString&, const char*) { abort(); }
CCharString __fastcall operator+(const char*, const CCharString&) { abort(); }
const CCharString& CCharString::operator=(const char*) { abort(); }
const CAnimationEntry& CThingCreatureBase::GetAnimFromName(const CCharString&, long) const { abort(); }
bool CThingCreatureBase::HasAnim(const CCharString&, const CAnimFilterBase&) const { abort(); }
CCreatureActionBase* CCombatActionBase::Clone() const { abort(); }
void CCombatActionBase::PerformAction() { abort(); }
bool CCreatureAction_GetOutOfBed::IsUsingAnimationMovement() const { abort(); }
CCreatureActionBase* CCreatureAction_GetOutOfBed::Clone() const { abort(); }
unsigned long CCreatureAction_GetOutOfBed::GetAnimExtraFlags() const { abort(); }
long CCreatureAction_GetOutOfBed::GetAnimDelayTime() const { abort(); }
void CCreatureAction_GetOutOfBed::FinishAction() { abort(); }
void CCreatureAction_GetOutOfBed::PerformAction() { abort(); }

struct CreatureActionLifetimeFixture {
    static bool check(const CCreatureAction_GetInBed& action, const CCharString& sleep, long getIn, long sleepIndex) {
        CCharString empty;
        return action.PBed.GetPItem() == boundBed && boundBed &&
               memcmp(&action.AnimGroup, &empty, sizeof empty) == 0 &&
               memcmp(&action.SleepAnimName, &sleep, sizeof sleep) == 0 &&
               action.BedGetInAnim == getIn && action.BedSleepAnim == sleepIndex;
    }
};
int main() {
    // Each boundary accepts an opaque object identity and never reads its storage.
    unsigned long creatures[4], beds[4];
    for (unsigned seed = 0; seed < 24; ++seed) {
        CAnimationEntry animation;
        CCharString sleep;
        expectedCreature = reinterpret_cast<CThingCreatureBase*>(&creatures[seed % 4]);
        expectedBed = reinterpret_cast<CThing*>(&beds[(seed / 2) % 4]);
        expectedAnimation = &animation;
        expectedGroup = (long)seed - 8;
        memcpy(&animation.GroupName, &expectedGroup, sizeof expectedGroup);
        unsigned long sleepIdentity = (unsigned long)&creatures[(seed + 1) % 4];
        memcpy(&sleep, &sleepIdentity, sizeof sleep);
        long getIn = (long)seed * 47 - 160, sleepIndex = 79 - (long)seed * 31;
        boundBed = 0;
        CCreatureAction_GetInBed action(*expectedCreature, *expectedBed, animation, sleep, getIn, sleepIndex);
        if (!CreatureActionLifetimeFixture::check(action, sleep, getIn, sleepIndex)) return 1;
    }
    if (baseCalls != 24 || handleSets != 24 || tableReads != 24) return 1;
    puts("0092e300_TEST PASS 24");
    return 0;
}
