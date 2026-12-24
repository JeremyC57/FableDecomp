// Leaf: ??0CCreatureAction_DragonTakeOffIntoFlying@@QAE@ABV0@@Z
// Grade: RELOCATION_MATCH (Fable landing 2026-10-19 after the Codex review hold: test uses a copy_model stand-in)
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// CCreatureAction_DragonTakeOffIntoFlying::CCreatureAction_DragonTakeOffIntoFlying(const CCreatureAction_DragonTakeOffIntoFlying&)
//   -- member-wise copy: combat-action base, the three points, the movement-point vector, the flag and the counted end action
// Retail: Fable.exe (TLC, VC7.1) @ 0x00953BC0, 0xC1 bytes. Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&)
//   0x0062F3B0 (manifest), the STLport vector<C3DVector> copy ctor 0x006F0810 (label "Vector_CopyFrom"); vtable
//   0x01293A7C = CCreatureAction_DragonTakeOffIntoFlying.
// Layout: PDB (Ego_r) names/types; the TLC CCombatActionBase is 0x114 bytes (PDB 0x12c), so retail offset = PDB - 0x18:
//   Dest +0x114, StartPos +0x120, PreviousPoint +0x12c, MovementPoints +0x138 (12-byte STLport vector), UsePreviousPoint
//   +0x144, PEndAction +0x148 (CCountedPointer: Data, Info; the shared CCPPointerInfo keeps RefCount at +0).
//   Local model: no engine/ header exists for these classes.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;
class CCreatureActionBase;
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
public:
    virtual ~CCombatActionBase();
    unsigned char _body[0x6c];
    CCombatActionBase(const CCombatActionBase& other);  // 0x0062F3B0
};
#include "engine/C3DVector.h"
template<class T> struct CRetailVector {                // STLport vector: begin/end/capacity
    T* m_first; T* m_last; T* m_end;
    CRetailVector(const CRetailVector& other);          // C3DVector: 0x006F0810
};
#include "engine/CCountedPointer.h"
class CCreatureAction_DragonTakeOffIntoFlying : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsMovementUsingPhysics() const;
public:
    C3DVector Dest;                                     // +0x114
    C3DVector StartPos;                                 // +0x120
    C3DVector PreviousPoint;                            // +0x12c
    CRetailVector<C3DVector> MovementPoints;            // +0x138
    bool UsePreviousPoint;                              // +0x144
    CCountedPointer<CCreatureActionBase> PEndAction;    // +0x148
    virtual ~CCreatureAction_DragonTakeOffIntoFlying();
    CCreatureAction_DragonTakeOffIntoFlying(const CCreatureAction_DragonTakeOffIntoFlying& other);
};
CCreatureAction_DragonTakeOffIntoFlying::CCreatureAction_DragonTakeOffIntoFlying(const CCreatureAction_DragonTakeOffIntoFlying& o)
    : CCombatActionBase(o), Dest(o.Dest), StartPos(o.StartPos), PreviousPoint(o.PreviousPoint),
      MovementPoints(o.MovementPoints), UsePreviousPoint(o.UsePreviousPoint), PEndAction(o.PEndAction)
{
}