#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CBRAINOUTPUT_PERFORM_ACTION_RESET_PASS32
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_SOUNDARG
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_CTOR_INLINE
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_RTTI_DECLS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#include "fable_game.h"
#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CAIStateGroup_SitRoundCampfire.h"
#include "engine/CCreatureAction_GetUpFromSitting.h"
#include "engine/campfire_types.h"
#include "engine/CTCIdleScheduler.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/GFROR13.h"

static int copies, destroyed;
inline CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer(){}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseObject::CBaseObject(): IntelligentPointer(0) {}
inline CBaseObject::~CBaseObject() {}
inline void CBaseObject::Validate() const { abort(); }
inline CCreatureActionBase::~CCreatureActionBase() {}
inline CCombatActionBase::~CCombatActionBase() { ++destroyed; }
inline CCombatActionBase::CCombatActionBase(const CCombatActionBase&) { ++copies; }
inline CCombatActionBase::CCombatActionBase(CThingCreatureBase&,long,const CSoundPair&) {}
inline void CCombatActionBase::SetCombatAnimation(const CCharString&) {}
inline CCharString::CCharString(const char* t,long): PStringData(0) {}
inline CCharString::~CCharString() {}
inline void CCreatureActionBase::EditUpdate(float) { abort(); }
inline void CCreatureActionBase::FinishAction() { abort(); }
inline bool CCreatureActionBase::IsPlayingAnimation() const { abort(); }
inline long CCreatureActionBase::GetAnimDelayTime() const { abort(); }
inline long CCreatureActionBase::GetAnimationIndex() const { abort(); }
inline long CCreatureActionBase::GetAnimationTransitionInTime() const { abort(); }
inline long CCreatureActionBase::GetAnimationTransitionOutTime() const { abort(); }
inline unsigned long CCreatureActionBase::GetAnimExtraFlags() const { abort(); }
inline void CCreatureActionBase::Initialise() { abort(); }
inline bool CCreatureActionBase::IsStrikeEvent(long) const { abort(); }
inline bool CCreatureActionBase::IsStrikeEventActive() const { abort(); }
inline bool CCreatureActionBase::IsStrikeAction() const { abort(); }
inline bool CCreatureActionBase::IsPartOfComboChain() const { abort(); }
inline bool CCreatureActionBase::IsStrikeEventFinishedBeingActive() const { abort(); }
inline bool CCreatureActionBase::IsVitalStrike() const { abort(); }
inline bool CCreatureActionBase::IsKnockdownStrike() const { abort(); }
inline bool CCreatureActionBase::IsBlockCounter() const { abort(); }
inline bool CCreatureActionBase::IsMeleeFlourish() const { abort(); }
inline bool CCreatureActionBase::IsActionWithStrikeEventHelperName() const { abort(); }
inline CCharString CCreatureActionBase::GetStrikeEventHelperName() const { abort(); }
inline bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const { abort(); }
inline void CCreatureActionBase::OnFrameUpdate(float) { abort(); }
inline bool CCreatureActionBase::IsQueuable() const { abort(); }
inline bool CCreatureActionBase::IsActionReadyForInterruption() const { abort(); }
inline bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(const C3DVector &) const { abort(); }
inline bool CCreatureActionBase::IsBlockable() const { abort(); }
inline bool CCreatureActionBase::IsAffectedByHaste() const { abort(); }
inline bool CCreatureActionBase::IsAffectedByHeroStats() const { abort(); }
inline bool CCreatureActionBase::IsPhysicsPushableByHero() const { abort(); }
inline bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance() const { abort(); }
inline bool CCreatureActionBase::IsAlwaysUseAnimationMovement() const { abort(); }
inline bool CCreatureActionBase::IsClearingMovementVector() const { abort(); }
inline bool CCreatureActionBase::IsToHaveEmptyHands() const { abort(); }
inline bool CCreatureActionBase::IsToReplaceItemIfRemoved() const { abort(); }
inline bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const { abort(); }
inline bool CCreatureActionBase::IsPreventingQuickAccessItemUsage() const { abort(); }
inline void CCreatureActionBase::SetHitter(const CThing &) { abort(); }
inline void CCreatureActionBase::SetHitDirection(C3DVector) { abort(); }
inline void CCreatureActionBase::SetHitPosition(C3DVector) { abort(); }
inline CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &) const { abort(); }
inline float CCreatureActionBase::GetTotalTimeSeconds() const { abort(); }
inline bool CCreatureActionBase::IsToEvadeAllHits() const { abort(); }
inline bool CCreatureActionBase::IsToCauseRecoil() const { abort(); }
inline bool CCreatureActionBase::IsAbleToBeAttacked() const { abort(); }
inline bool CCreatureActionBase::IsPlayHitResponse() const { abort(); }
inline bool CCreatureActionBase::IsPreventingNormalMovement() const { abort(); }
inline bool CCreatureActionBase::IsPreventingLookTurning() const { abort(); }
inline void CCreatureActionBase::OnBlowBlocked(bool) { abort(); }
inline void CCreatureActionBase::OnFollowUpActionFailedToAdd() { abort(); }
inline void CCreatureActionBase::UpdateActionRunningTime() { abort(); }
inline bool CCreatureActionBase::IsDecapitatingAttack() const { abort(); }
inline bool CCreatureActionBase::PreventSneaking() const { abort(); }
inline void CCreatureActionBase::FrameUpdate() { abort(); }
inline bool CCreatureActionBase::IsUsingAnimationMovement() const { abort(); }
inline bool CCreatureActionBase::IsUsingForcedMovement() const { abort(); }
inline bool CCreatureActionBase::IsMovementUsingPhysics() const { abort(); }
inline void CCreatureActionBase::UpdateActionMoveToPos() { abort(); }
inline void CCreatureActionBase::InitialiseActionMovement() { abort(); }
inline float CCreatureActionBase::GetFrameUpdateTime() const { abort(); }
inline float CCreatureActionBase::GetActionSpeedParameter() const { abort(); }
inline float CCreatureActionBase::GetActionStartRunningTimeSeconds() const { abort(); }
inline bool CCreatureActionBase::OverrideFaceWithDefault() const { abort(); }
inline bool CCreatureActionBase::AllowsCombinationAnims() const { abort(); }
inline bool CCreatureActionBase::CanAnimationTransitionOut() const { abort(); }
inline void CCreatureActionBase::OnAnimationLoaded() { abort(); }
inline bool CCreatureActionBase::WaitForMeshToLoad() const { abort(); }
inline void CCombatActionBase::PerformAction() { abort(); }
inline CCreatureActionBase* CCombatActionBase::Clone() const { abort(); }
inline void CCreatureAction_GetUpFromSitting::PerformAction() { abort(); }
inline void CCreatureAction_GetUpFromSitting::Initialise(){abort();}
inline bool CCreatureAction_GetUpFromSitting::IsPreventingNormalMovement()const{abort();}
inline bool CCreatureAction_GetUpFromSitting::IsPreventingLookTurning()const{abort();}
inline bool CCreatureAction_GetUpFromSitting::IsMovementUsingPhysics()const{abort();}
inline void CCreatureAction_GetUpFromSitting::OnAnimationLoaded(){abort();}
inline C3DVector CCombatActionBase::GetNextPos() const { abort(); }
inline bool CCombatActionBase::IsToUseRotationInAnimation() const { abort(); }
inline bool CCombatActionBase::IsToAlignWithGroundNormal() const { abort(); }
inline bool CCombatActionBase::IsToFaceTarget() const { abort(); }
inline bool CCombatActionBase::IsToFaceTargetAtStart() const { abort(); }
inline C3DVector CCombatActionBase::GetActionMovementVector() const { abort(); }
inline bool CCombatActionBase::IsToPerformActionOnStrike() const { abort(); }
inline bool CCombatActionBase::IsToHitProneThings() const { abort(); }
inline float CCombatActionBase::GetIsToFaceTargetCone() const { abort(); }
inline float CCombatActionBase::GetIsToFaceTargetMinDist() const { abort(); }
inline float CCombatActionBase::GetDamageMultiplier() const { abort(); }
inline void CCombatActionBase::FrameUpdate() { abort(); }
inline void CCombatActionBase::OnAnimationLoaded() { abort(); }
inline void CCombatActionBase::FinishAction() { abort(); }
inline long CCombatActionBase::GetAnimDelayTime() const { abort(); }
inline long CCombatActionBase::GetAnimationIndex() const { abort(); }
inline long CCombatActionBase::GetAnimationTransitionInTime() const { abort(); }
inline unsigned long CCombatActionBase::GetAnimExtraFlags() const { abort(); }
inline bool CCombatActionBase::IsStrikeEvent(long) const { abort(); }
inline bool CCombatActionBase::IsStrikeEventActive() const { abort(); }
inline bool CCombatActionBase::IsStrikeAction() const { abort(); }
inline bool CCombatActionBase::IsStrikeEventFinishedBeingActive() const { abort(); }
inline CCharString CCombatActionBase::GetStrikeEventHelperName() const { abort(); }
inline bool CCombatActionBase::IsActionReadyForInterruption() const { abort(); }
inline bool CCombatActionBase::IsActionReadyForInterruptionByMovement(const C3DVector&) const { abort(); }
inline float CCombatActionBase::GetTotalTimeSeconds() const { abort(); }
inline void CCombatActionBase::OnBlowBlocked(bool) { abort(); }
inline void CCombatActionBase::UpdateActionRunningTime() { abort(); }
inline float CCombatActionBase::GetFrameUpdateTime() const { abort(); }
inline bool CCombatActionBase::AllowsCombinationAnims() const { abort(); }
inline bool CCombatActionBase::IsVitalStrike() const { abort(); }
inline bool CCombatActionBase::IsKnockdownStrike() const { abort(); }
inline bool CCombatActionBase::IsBlockCounter() const { abort(); }
inline bool CCombatActionBase::IsMeleeFlourish() const { abort(); }
inline bool CCombatActionBase::IsActionWithStrikeEventHelperName() const { abort(); }
inline bool CCombatActionBase::IsBlockable() const { abort(); }
inline CTCWeaponTrail* CCombatActionBase::GetWeaponTrailUsedInStrikeAction(long&) const { abort(); }
inline bool CCombatActionBase::IsDecapitatingAttack() const { abort(); }
inline bool CCombatActionBase::IsUsingAnimationMovement() const { abort(); }
inline bool CCombatActionBase::IsMovementUsingPhysics() const { abort(); }
inline void CCombatActionBase::UpdateActionMoveToPos() { abort(); }
inline void CCombatActionBase::InitialiseActionMovement() { abort(); }
inline void CCombatActionBase::Initialise(){abort();}

int main() {
    typedef CCreatureAction_GetUpFromSitting Action;
    union { double alignment; unsigned char image[sizeof(CThingCreatureBase)]; } creature;
    CThingCreatureBase& ref=*reinterpret_cast<CThingCreatureBase*>(creature.image);
    CCharString anim("sit");
    for (int i=0;i<512;++i) {
        Action src(ref,anim,i,(i&1)!=0);
        copies=destroyed=0;
        {
            Action check(src);
            if (copies!=1) return 1;
        }
        if (destroyed!=1) return 2;

        CCreatureActionBase* copy=src.CCreatureAction_GetUpFromSitting::Clone();
        if (!copy || copies!=2 || copy==&src) return 3;
        if (memcmp((char*)copy+0x114,(char*)&src+0x114,5)) return 4;
        delete copy;
        if (destroyed!=2) return 5;
    }
    puts("00860290_TEST PASS");
    return 0;
}
