// CCreatureAction_SitDown::Clone() const -- `return new CCreatureAction_SitDown(*this);` with the implicit copy constructor inline: the CCreatureActionBase copy, the own vtable store, then the PSitMode member's out-of-line copy constructor; null when the allocation fails
// Leaf: ?Clone@CCreatureAction_SitDown@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AE2A0, 65 bytes (+ int3 padding to 80), thiscall, plain `ret`, returns the copy.
// Identity (proven): CCreatureAction_SitDown::Clone() const (Ego_r.pdb ?Clone@CCreatureAction_SitDown@@UBEPAVCCreatureActionBase@@XZ); evidence: it is
//   slot 11 of the CCreatureAction_SitDown vtable 0x012781FC (RTTI .?AVCCreatureAction_SitDown@@), the same vtable it stores into the 0xB0-byte copy.
// Label: the manifest's "CCreatureAction_SitDown::Clone" is propagated across byte-identical bodies (family J017: six creature-action Clone
//   bodies with one out-of-line member copy; retail has no identical-code folding, so each address is one class's Clone).
// Callees: operator new(unsigned int) (import thunk 0x00BFEA1A), CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) 0x0062EBC0
//   (??0CCreatureActionBase@@QAE@ABV0@@Z, catalog-bound and in Ego_r.pdb), CCountedPointer<NCreatureMode::CModeSitBase>::CCountedPointer(const CCountedPointer&) 0x008AA6A0 (??0?$CCountedPointer@VCModeSitBase@NCreatureMode@@@@QAE@ABV0@@Z, unbound in the catalog; FableWin.pdb spelling).
// Layout: retail CCreatureActionBase is 0xA8 bytes (12-byte STLport containers; Ego_r.pdb 0xB4), so PSitMode (Ego_r.pdb's only own
//   member, CCountedPointer<NCreatureMode::CModeSitBase>) sits at +0xA8 and the class is 0xB0 bytes. Local model: the generated engine headers for these
//   classes carry the Ego_r (Dinkumware) layout and a data-member vptr, which cannot give the retail offsets or a vtable store.
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
namespace NCreatureMode { class CModeSitBase; }
class CCPPointerInfo;
template <class T> class CCountedPointer {      // 8 bytes (Ego_r.pdb)
public:
    CCountedPointer(const CCountedPointer<T>& other);   // out of line
    T*              Data;
    CCPPointerInfo* Info;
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
                         // 0xA8 bytes in retail (vptr first)
public:
    CCreatureActionBase(const CCreatureActionBase& other);   // 0x0062EBC0
    unsigned char _body[0xa0];
};

class CCreatureAction_SitDown : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual unsigned long GetAnimExtraFlags() const;
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsPreventingNormalMovement() const;
    virtual bool IsPreventingLookTurning() const;
    virtual bool IsOverrideableByActionOfSamePriority() const;
    virtual CCreatureActionBase *Clone() const;

public:
    virtual ~CCreatureAction_SitDown();
    CCountedPointer<NCreatureMode::CModeSitBase> PSitMode;   // +0xA8
};

CCreatureActionBase* CCreatureAction_SitDown::Clone() const
{
    return new CCreatureAction_SitDown(*this);
}