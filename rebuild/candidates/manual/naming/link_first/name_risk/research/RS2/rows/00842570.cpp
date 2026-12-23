// CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase*, CAnimationEntry*, const CSoundPair&, bool, bool, bool, long, long) -- base CCreatureActionBase(owner, -1.0, 1.0, animation, sound, c, d), then the play flags (not looping)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00842570, length 106 bytes (+ int3 padding). Vtable 0x01273A0C.
// Callees: CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, float, float, CAnimationEntry*, const CSoundPair&, long, long) @ 0x00693B30.
// Shape: the 0x008424F0 overload with the animation entry passed in directly (no lookup); `ret 20h`; initialiser-list members.
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
class CThingCreatureBase;
class CThing;
class CAnimationEntry;
class CCharString;
class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor (register-zeroed stack stores)
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};
class CCreatureActionBase : public CBaseObject {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CCreatureActionBase();
    virtual void EditUpdate(float);
    virtual void PerformAction() = 0;
    virtual void FinishAction();
    virtual bool IsPlayingAnimation() const;
    virtual long GetAnimDelayTime() const;
    virtual long GetAnimationIndex() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual long GetAnimationTransitionOutTime() const;
    virtual unsigned long GetAnimExtraFlags() const;
    virtual CCreatureActionBase *Clone() const = 0;
    virtual void Initialise();
    virtual bool IsStrikeEvent(long) const;
    virtual bool IsStrikeEventActive() const;
    virtual bool IsStrikeAction() const;
    virtual bool IsPartOfComboChain() const;
    virtual bool IsStrikeEventFinishedBeingActive() const;
    virtual bool IsVitalStrike() const;
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockCounter() const;
    virtual bool IsMeleeFlourish() const;
    virtual bool IsActionWithStrikeEventHelperName() const;
    virtual CCharString GetStrikeEventHelperName() const;
    virtual bool IsOverrideableByActionOfSamePriority() const;
    virtual void OnFrameUpdate(float);
    virtual bool IsQueuable() const;
    virtual bool IsActionReadyForInterruption() const;
    virtual bool IsActionReadyForInterruptionByMovement(const C3DVector &) const;
    virtual bool IsBlockable() const;
    virtual bool IsAffectedByHaste() const;
    virtual bool IsAffectedByHeroStats() const;
    virtual bool IsPhysicsPushableByHero() const;
    virtual bool IsAlwaysPhysicsPushableBySelfAvoidance() const;
    virtual bool IsAlwaysUseAnimationMovement() const;
    virtual bool IsClearingMovementVector() const;
    virtual bool IsToHaveEmptyHands() const;
    virtual bool IsToReplaceItemIfRemoved() const;
    virtual bool IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const;
    virtual bool IsPreventingQuickAccessItemUsage() const;
    virtual void SetHitter(const CThing &);
    virtual void SetHitDirection(C3DVector);
    virtual void SetHitPosition(C3DVector);
    virtual CTCWeaponTrail *GetWeaponTrailUsedInStrikeAction(long &) const;
    virtual float GetTotalTimeSeconds() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsToCauseRecoil() const;
    virtual bool IsAbleToBeAttacked() const;
    virtual bool IsPlayHitResponse() const;
    virtual bool IsPreventingNormalMovement() const;
    virtual bool IsPreventingLookTurning() const;
    virtual void OnBlowBlocked(bool);
    virtual void OnFollowUpActionFailedToAdd();
    virtual void UpdateActionRunningTime();
    virtual bool IsDecapitatingAttack() const;
    virtual bool PreventSneaking() const;
protected:
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsUsingForcedMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void UpdateActionMoveToPos();
    virtual void InitialiseActionMovement();
    virtual float GetFrameUpdateTime() const;
    virtual float GetActionSpeedParameter() const;
    virtual float GetActionStartRunningTimeSeconds() const;
    virtual bool OverrideFaceWithDefault() const;
    virtual bool AllowsCombinationAnims() const;
    virtual bool CanAnimationTransitionOut() const;
    virtual void OnAnimationLoaded();
    virtual bool WaitForMeshToLoad() const;
 public:                // retail sizeof 0xa8
    unsigned char _body[0xa0];
    CCreatureActionBase(CThingCreatureBase* owner, float a, float b, CAnimationEntry* animation, const CSoundPair& sound, long c, long d);   // 0x00693B30
};

class CCreatureAction_PlayAnimation : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void FinishAction();
    virtual bool IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const;
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x01273A0C; members = engine header names (PDB +0xb4.. sit 0xc high)
    bool UseAnimationMovement;              // +0xa8
    bool UsePhysics;                        // +0xa9
    bool StayOnLastFrame;                   // +0xaa
    bool Looping;                           // +0xab
    long NumberOfTimesToLoop;               // +0xac
    bool AnimMayNeedCameraPositionUpdatedInSpeakAndWait;   // +0xb0
    CCreatureAction_PlayAnimation(CThingCreatureBase* owner, CAnimationEntry* animation, const CSoundPair& sound,
                                  bool useAnimationMovement, bool usePhysics, bool cameraUpdate, long c, long d);
};

CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase* owner, CAnimationEntry* animation, const CSoundPair& sound,
                                                             bool useAnimationMovement, bool usePhysics, bool cameraUpdate, long c, long d)
    : CCreatureActionBase(owner, -1.0f, 1.0f, animation, sound, c, d)
    , UseAnimationMovement(useAnimationMovement)
    , UsePhysics(usePhysics)
    , StayOnLastFrame(false)
    , Looping(false)
    , NumberOfTimesToLoop(0)
    , AnimMayNeedCameraPositionUpdatedInSpeakAndWait(cameraUpdate)
{
}