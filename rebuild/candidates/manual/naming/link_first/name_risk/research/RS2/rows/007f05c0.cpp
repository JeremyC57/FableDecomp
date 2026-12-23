// CCombatAction_GenericStrikeResponseKnockdownRecover::CCombatAction_GenericStrikeResponseKnockdownRecover(CThingCreatureBase& creature, bool flip) -- the base constructor with both arguments, then this class's vtable
// Leaf: ??0CCombatAction_GenericStrikeResponseKnockdownRecover@@QAE@AAVCThingCreatureBase@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F05C0, 32 bytes (+ int3 padding), thiscall, `ret 8`. Vtable 0x0127191C.
// Identity (proven): CCombatAction_GenericStrikeResponseKnockdownRecover::CCombatAction_GenericStrikeResponseKnockdownRecover(CThingCreatureBase& creature, bool flip); evidence: the stored vtable 0x0127191C's RTTI is CCombatAction_GenericStrikeResponseKnockdownRecover (<- ...RecoverBase <- CCombatActionBase <- CCreatureActionBase); the base call 0x00867AF0 stores ...RecoverBase's vtable 0x01271BAC; built by the FinishAction of CCombatAction_GenericStrikeResponseKnockdown 0x00867B40 and of CCombatAction_GenericResponseToExplosion 0x00867D20; FableWin.pdb ??0CCombatAction_GenericStrikeResponseKnockdownRecover@@QAE@AAVCThingCreatureBase@@_N@Z.
// Label: the manifest's "CDrawAutoPickups" is propagated (family J100: five byte-identical two-argument forwarding constructors;
//   retail has no identical-code folding).
// Callees: CCombatAction_GenericStrikeResponseKnockdownRecoverBase::CCombatAction_GenericStrikeResponseKnockdownRecoverBase(CThingCreatureBase&, bool) 0x00867AF0.
// Layout: the base 0x00867AF0 builds the CCombatActionBase part, stores its own vtable 0x01271BAC, clears CanBeHit (+0x114) and stores the bool as Flip (+0x115; Ego_r.pdb CanBeHit +0x12C / Flip +0x12D, retail's CCombatActionBase is 0x18 smaller). Local polymorphic partial views (the engine headers of this chain, where they exist, are Ego_r layouts
//   with the vptr as a data word); the class adds no members.
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
class CThingCreatureBase;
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
                               // partial view: polymorphic root (RTTI CCreatureActionBase <- CBaseObject <- CBaseClass)
public:
};
class CCombatActionBase : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void FrameUpdate();
    virtual void UpdateActionRunningTime();
    virtual float GetFrameUpdateTime() const;
    virtual void PerformAction();
    virtual void Initialise();
    virtual long GetAnimationIndex() const;
    virtual float GetTotalTimeSeconds() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual long GetAnimDelayTime() const;
    virtual bool AllowsCombinationAnims() const;
    virtual bool IsActionReadyForInterruption() const;
    virtual bool IsActionReadyForInterruptionByMovement(const C3DVector &) const;
    virtual unsigned long GetAnimExtraFlags() const;
    virtual void OnBlowBlocked(bool);
    virtual C3DVector GetNextPos() const;
    virtual bool IsStrikeAction() const;
    virtual bool IsStrikeEvent(long) const;
    virtual bool IsStrikeEventActive() const;
    virtual bool IsStrikeEventFinishedBeingActive() const;
    virtual bool IsToUseRotationInAnimation() const;
    virtual bool IsToAlignWithGroundNormal() const;
    virtual bool IsToFaceTarget() const;
    virtual bool IsToFaceTargetAtStart() const;
    virtual C3DVector GetActionMovementVector() const;
    virtual bool IsToPerformActionOnStrike() const;
    virtual bool IsToHitProneThings() const;
    virtual float GetIsToFaceTargetCone() const;
    virtual float GetIsToFaceTargetMinDist() const;
    virtual CCharString GetStrikeEventHelperName() const;
    virtual float GetDamageMultiplier() const;
protected:
    virtual CCreatureActionBase *Clone() const;
    virtual void UpdateActionMoveToPos();
    virtual bool IsVitalStrike() const;
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockCounter() const;
    virtual bool IsMeleeFlourish() const;
    virtual bool IsDecapitatingAttack() const;
    virtual bool IsBlockable() const;
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void InitialiseActionMovement();
    virtual void FinishAction();
    virtual CTCWeaponTrail *GetWeaponTrailUsedInStrikeAction(long &) const;
    virtual bool IsActionWithStrikeEventHelperName() const;
    virtual void OnAnimationLoaded();
     // partial view
public:
    virtual ~CCombatActionBase();
};
class CCombatAction_GenericStrikeResponseKnockdownRecoverBase : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void FinishAction();
    virtual void FrameUpdate();
    virtual long GetAnimationTransitionInTime() const;
    virtual bool IsActionReadyForInterruption() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsOverrideableByActionOfSamePriority() const;
    virtual void OnAnimationLoaded();
   // partial view (retail CanBeHit +0x114, Flip +0x115)
public:
    CCombatAction_GenericStrikeResponseKnockdownRecoverBase(CThingCreatureBase& creature, bool flip);   // 0x00867AF0
    virtual ~CCombatAction_GenericStrikeResponseKnockdownRecoverBase();
};
class CCombatAction_GenericStrikeResponseKnockdownRecover : public CCombatAction_GenericStrikeResponseKnockdownRecoverBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;

public:
    CCombatAction_GenericStrikeResponseKnockdownRecover(CThingCreatureBase& creature, bool flip);
    virtual ~CCombatAction_GenericStrikeResponseKnockdownRecover();
};

CCombatAction_GenericStrikeResponseKnockdownRecover::CCombatAction_GenericStrikeResponseKnockdownRecover(CThingCreatureBase& creature, bool flip)
    : CCombatAction_GenericStrikeResponseKnockdownRecoverBase(creature, flip)
{
}