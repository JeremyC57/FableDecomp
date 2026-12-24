// CCreatureAction_DragonSwoop::CCreatureAction_DragonSwoop(const CCreatureAction_DragonSwoop&) -- implicit copy constructor: base copy, own vtable, the three swoop points
// Leaf: ??0CCreatureAction_DragonSwoop@@QAE@ABV0@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail 0x008F57F0, 0x51 bytes, thiscall `ret 4`. Manifest label "CCombatActionBase_CopyConstructor" (_global) is
//   propagated: the vtable stored is 0x012887D4 (RTTI .?AVCCreatureAction_DragonSwoop@@) and the only caller is the
//   landed CCreatureAction_DragonSwoop::Clone 0x008F57C0 (`new` of 0x138 bytes). PDB: `??0CCreatureAction_DragonSwoop@@QAE@ABV0@@Z`.
// Callee: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0.
// Layout: retail CCombatActionBase is 0x114 bytes, SwoopPoints C3DVector[3] at +0x114 (Ego_r.pdb +0x12C and sizeof 0x150:
//   the engine header carries PDB offsets, so this source keeps a local model).
// Shape: the compiler-GENERATED copy constructor, emitted out of line because C3DVector declares a memberwise copy ctor
//   (the class's implicit copy is then non-trivial) and a `new T(other)` references it (in retail Clone 0x008F57C0, here the helper below): base copy call, vtable
//   store, then the array copied by a 3-iteration loop of element copy ctors (VC's strength-reduced `[eax-8]`/`[edx+eax]`
//   addressing).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/C3DVector.h"
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;

class CCreatureActionBase;

class CCombatActionBase : public CCreatureActionBase {   // retail sizeof 0x114
public:
    virtual ~CCombatActionBase();   // 0x0062E900, called by the deleting destructors of the derived classes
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
public:
    unsigned char _body[0x6c];
    CCombatActionBase(const CCombatActionBase& other);   // 0x0062F3B0
};

class CCreatureAction_DragonSwoop : public CCombatActionBase {   // vtable 0x012887D4, sizeof 0x138
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual long GetAnimDelayTime() const;
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void Initialise();
    virtual void FrameUpdate();
public:
    C3DVector SwoopPoints[3];                   // +0x114 (PDB +0x12c: retail CCombatActionBase is 0x18 smaller)
};

namespace {
// Fidelity: scaffolding, not retail. Copies one action, so that this unit holds the implicit copy constructor above, as Clone 0x008F57C0 does in retail. Never called.
CCreatureActionBase* CopyDragonSwoop(const CCreatureAction_DragonSwoop& other)
{
    return new CCreatureAction_DragonSwoop(other);
}
}
