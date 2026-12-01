// Leaf: ?OnCreate@CCombatSequence_VillagerComboUnblockable@@UAEXXZ
// CCombatSequence_VillagerComboUnblockable::OnCreate -- enqueue two interruptable mid-attacks and one non-blockable villager knockdown action.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Retail address 0x00908b50, 296 bytes. Native sequence fields are owner +0x1c and target +0x20. The first two actions use the audited 81-slot InterruptableMidAttack hierarchy and inline CCombatActionBase ctor 0x00857f30 (code 150, zero sound pair); the third is the external RTTI-confirmed VillagerAttackKnockdown ctor 0x0097cf90 (PDB9A2B60 two Creature references, native zero-offset Thing base view, Blockable=false).
// Counted-pointer reset is 0x00905fd0, AddAction 0x008b0b10, and base OnCreate 0x008b0650. The interruptable action has native size 0x118; its +0x114 InterruptTime remains uninitialized by this ctor.
#define CCombatSequence_VillagerComboUnblockable CCombatSequence_VillagerComboUnblockable_PDB
#include "engine/CCombatSequence_VillagerComboUnblockable.h"
#undef CCombatSequence_VillagerComboUnblockable
#define CCreatureActionBase CCreatureActionBase_PDB
#include "engine/CCreatureActionBase.h"
#undef CCreatureActionBase
#define CCombatActionBase CCombatActionBase_PDB
#include "engine/_quarantine/CCombatActionBase.h"
#undef CCombatActionBase
#define CCreatureAction_InterruptableMidAttack CCreatureAction_InterruptableMidAttack_PDB
#include "engine/CCreatureAction_InterruptableMidAttack.h"
#undef CCreatureAction_InterruptableMidAttack
#define CCreatureAction_VillagerAttackKnockdown CCreatureAction_VillagerAttackKnockdown_PDB
#include "engine/CCreatureAction_VillagerAttackKnockdown.h"
#undef CCreatureAction_VillagerAttackKnockdown
#define CThingCreatureBase CThingCreatureBase_PDB
#include "engine/CThingCreatureBase.h"
#undef CThingCreatureBase
#define CThing CThing_PDB
#include "engine/_quarantine/CThing.h"
#undef CThing
#include "fable_string.h"
// HP36 (RHP34-3 unit 00905fd0): the row-local SCountBlock / CCountedPointer stand-in (callee ?Reset_00905fd0@CCountedPointer@@QAEXPAX@Z) moved
//   onto engine/CCountedPointer.h's CCountedPointer<CCombatActionBase> with the declaration-only Reset (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL):
//   the call binds FableWin.pdb ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z (0x00905FD0, respelled in the same unit);
//   the local is Ego_r.pdb's CCombatAction {CreatureAction} (the landed 0x009068A0 family form), handed to PushAction as itself.
//   AddAction(const CCountedPointer&) respelled PushAction(CCombatAction&) (0x008B0B10's PDB self).

class CThingCreatureBase;
class CThing;
#include "engine/C3DVector.h"
class CTCWeaponTrail;
class CCreatureActionBase { public:
    virtual ~CCreatureActionBase();
    virtual void Validate() const;
    virtual void EditUpdate(float elapsed);
    virtual void PerformAction();
    virtual void FinishAction();
    virtual bool IsPlayingAnimation() const;
    virtual long GetAnimDelayTime() const;
    virtual long GetAnimationIndex() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual long GetAnimationTransitionOutTime() const;
    virtual unsigned long GetAnimExtraFlags() const;
    virtual CCreatureActionBase* Clone() const;
    virtual void Initialise();
    virtual bool IsStrikeEvent(long event) const;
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
    virtual void OnFrameUpdate(float elapsed);
    virtual bool IsQueuable() const;
    virtual bool IsActionReadyForInterruption() const;
    virtual bool IsActionReadyForInterruptionByMovement(const C3DVector& vector) const;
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
    virtual void SetHitter(const CThing& thing);
    virtual void SetHitDirection(C3DVector direction);
    virtual void SetHitPosition(C3DVector position);
    virtual CTCWeaponTrail* GetWeaponTrailUsedInStrikeAction(long& id) const;
    virtual float GetTotalTimeSeconds() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsToCauseRecoil() const;
    virtual bool IsAbleToBeAttacked() const;
    virtual bool IsPlayHitResponse() const;
    virtual bool IsPreventingNormalMovement() const;
    virtual bool IsPreventingLookTurning() const;
    virtual void OnBlowBlocked(bool blocked);
    virtual void OnFollowUpActionFailedToAdd();
    virtual void UpdateActionRunningTime();
    virtual bool IsDecapitatingAttack() const;
    virtual bool PreventSneaking() const;
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsUsingForcedMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void UpdateActionMoveToPos();
    virtual void InitialiseActionMovement();
    virtual float GetFrameUpdateTime() const;
    virtual float GetActionSpeedParameter() const;
    protected: virtual float GetActionStartRunningTimeSeconds() const; public:   // ?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ (Ego_r + FableWin; the self of 0x006923A0; NF515 F514-1, was public)
    virtual bool OverrideFaceWithDefault() const;
    virtual bool AllowsCombinationAnims() const;
    virtual bool CanAnimationTransitionOut() const;
    virtual void OnAnimationLoaded();
    virtual bool WaitForMeshToLoad() const;
    unsigned char nativeFields[0xa4]; // native ActionBase70 slots, size0xa8
};
class CSoundPair { public: long first; long last; CSoundPair() : first(0), last(0) { } };
class CCombatActionBase : public CCreatureActionBase { public:
    virtual ~CCombatActionBase();
    virtual void PerformAction();
    protected: virtual void FinishAction(); public:
    virtual long GetAnimDelayTime() const;
    virtual long GetAnimationIndex() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual unsigned long GetAnimExtraFlags() const;
    virtual bool IsStrikeEvent(long event) const;
    virtual bool IsStrikeEventActive() const;
    virtual bool IsStrikeAction() const;
    virtual bool IsStrikeEventFinishedBeingActive() const;
    virtual bool IsVitalStrike() const;
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockCounter() const;
    virtual bool IsMeleeFlourish() const;
    virtual bool IsActionWithStrikeEventHelperName() const;
    virtual CCharString GetStrikeEventHelperName() const;
    virtual bool IsActionReadyForInterruption() const;
    virtual bool IsActionReadyForInterruptionByMovement(const C3DVector& vector) const;
    virtual bool IsBlockable() const;
    virtual CTCWeaponTrail* GetWeaponTrailUsedInStrikeAction(long& id) const;
    virtual float GetTotalTimeSeconds() const;
    virtual void OnBlowBlocked(bool blocked);
    virtual void UpdateActionRunningTime();
    virtual bool IsDecapitatingAttack() const;
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void UpdateActionMoveToPos();
    protected: virtual void InitialiseActionMovement(); public:   // ?InitialiseActionMovement@CCombatActionBase@@MAEXXZ (Ego_r + FableWin; NF515, was public: the F514-1 shape)
    virtual bool AllowsCombinationAnims() const;
    protected: virtual void OnAnimationLoaded(); public:   // ?OnAnimationLoaded@CCombatActionBase@@MAEXXZ (Ego_r + FableWin; NF384, was public)
    virtual C3DVector GetNextPos() const;
    virtual bool IsToUseRotationInAnimation() const;
    virtual bool IsToAlignWithGroundNormal() const;
    virtual bool IsToFaceTarget() const;
    virtual bool IsToFaceTargetAtStart() const;
    virtual C3DVector GetActionMovementVector() const;
    virtual bool IsToPerformActionOnStrike() const;
    virtual bool IsToHitProneThings() const;
    virtual float GetIsToFaceTargetCone() const;
    virtual float GetIsToFaceTargetMinDist() const;
    virtual float GetDamageMultiplier() const;
    unsigned char nativeCombatFields[0x6c]; // retail extends the native 0xa8 action base to 0x114
    CCombatActionBase(CThingCreatureBase& owner, CThing& target, long actionCode, const CSoundPair& sounds); // 0x00857F30
};
class CCreatureAction_VillagerAttackKnockdown : public CCombatActionBase { public:
    bool Blockable;                   // native +0x114; PDB donor offset +0x12c
    unsigned char nativePadding[3];
    CCreatureAction_VillagerAttackKnockdown(CThingCreatureBase& owner, CThingCreatureBase& target, bool blockable); // 0x0097CF90
};
class CCreatureAction_InterruptableMidAttack : public CCombatActionBase { public:
    long InterruptTime; // +0x114 native; intentionally untouched by this ctor
    virtual ~CCreatureAction_InterruptableMidAttack();
    virtual CCreatureActionBase* Clone() const;
    virtual void Initialise();
    virtual bool IsPartOfComboChain() const;
    virtual void FrameUpdate();
    virtual bool IsToFaceTargetAtStart() const;
    CCreatureAction_InterruptableMidAttack(CThingCreatureBase& owner, CThing& target)
        : CCombatActionBase(owner, target, 150, CSoundPair()) { }
};
#ifdef _MSC_VER
typedef char CCombatActionBaseNativeSize[(sizeof(CCombatActionBase) == 0x114) ? 1 : -1];
#endif
#ifdef _MSC_VER
typedef char CCreatureAction_VillagerAttackKnockdownNativeSize[(sizeof(CCreatureAction_VillagerAttackKnockdown) == 0x118) ? 1 : -1];
#endif
#ifdef _MSC_VER
typedef char CCreatureAction_InterruptableMidAttackNativeSize[(sizeof(CCreatureAction_InterruptableMidAttack) == 0x118) ? 1 : -1];
#endif
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "engine/CCountedPointer.h"
class CCombatAction {                                    // Ego_r.pdb, 8 bytes (the CCountedPointer the sequence queues)
public:
    CCountedPointer<CCombatActionBase> CreatureAction;   // +0x00
};
class CCombatSequenceBase { public:
    virtual void _v00(); // slot 0 (not modelled); no sequence vtable is emitted by this caller
    unsigned char nativePrefix[0x18];
    CThingCreatureBase* Creature; // native +0x1c (donor base header has a 4-byte difference)
    CThingCreatureBase* Target;               // native +0x20
    CThingCreatureBase& GetCreature()const{return *Creature;}
    CThingCreatureBase& GetTarget()const{return *Target;}
    // HP36: callee 0x008B0B10 binds its PDB spelling ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z (its self; was the stand-in
    // ?AddAction@CCombatSequenceBase@@QAEXABUCCountedPointer@@@Z, the NF439 respell the sibling rows took).
    protected: void PushAction(CCombatAction& action); public: // 0x008B0B10
    virtual void OnCreate(); // 0x008B0650 ?OnCreate@CCombatSequenceBase@@UAEXXZ (both PDBs; called qualified below)
};
struct CCombatSequence_VillagerComboUnblockable : CCombatSequenceBase {
    virtual void OnCreate(); // rtti-vtables CCombatSequence_VillagerComboUnblockable slot 1; PDB UAE
};
#include <stddef.h>
void* operator new(size_t); // 0x00BFEA1A
void operator delete(void*) throw(); // 0x00BFE9BC
void CCombatSequence_VillagerComboUnblockable::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_InterruptableMidAttack(*Creature, reinterpret_cast<CThing&>(*Target)));
    CCombatSequenceBase::PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_InterruptableMidAttack(*Creature, reinterpret_cast<CThing&>(*Target)));
    CCombatSequenceBase::PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_VillagerAttackKnockdown(GetCreature(),GetTarget(),false));
    CCombatSequenceBase::PushAction(action);
    CCombatSequenceBase::OnCreate();
}