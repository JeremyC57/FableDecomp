// CCreatureAction_DragonFlight::Clone() const -- new CCreatureAction_DragonFlight(*this): the implicit copy constructor inline (CCombatActionBase copy, vtable, FaceTarget, TurnRate)
// Leaf: ?Clone@CCreatureAction_DragonFlight@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F5740, 71 bytes, thiscall, plain `ret`.
// Identity (proven): vtable 0x01288544 slot 11 (the Clone slot; 0x01288570 is this function's only reference), RTTI
//   .?AVCCreatureAction_DragonFlight@@ (rtti-vtables.tsv), and the body stores that same vtable into the copy. Ego_r.pdb /
//   FableWin.pdb ?Clone@CCreatureAction_DragonFlight@@UBEPAVCCreatureActionBase@@XZ. RTTI base: CCreatureAction_DragonFlight :
//   CCombatActionBase : CCreatureActionBase, so the base copy is ??0CCombatActionBase@@QAE@ABV0@@Z 0x0062F3B0 (bound so).
//   It allocates 0x11C bytes = the retail sizeof (engine/CCreatureAction_DragonFlight.h: Ego_r 0x134 less the
//   CCombatActionBase shrink 0x12C -> 0x114). The manifest label is right.
// Callees: operator new 0x00BFEA1A, CCombatActionBase::CCombatActionBase(const CCombatActionBase&) 0x0062F3B0.
// Layout: Ego_r.pdb members FaceTarget (bool, retail +0x114: `mov al` byte copy) and TurnRate (float, retail +0x118: copied
//   through ecx by the implicit copy constructor). engine/CCreatureAction_DragonFlight.h and engine/CCreatureActionBase.h
//   flatten the vptr into a data member, so the
//   polymorphic base chain with its out-of-line copy constructor is modelled locally over the same offsets (the landed
//   CCreatureAction_TentacleStrikeLoop::Clone model, 0x008CFB70).
// Shape (family K037): `return new X(*this);` with X's implicit copy constructor inlined; null-tested allocation.
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_VT_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;
class CCombatActionBase : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CCombatActionBase();                       // 0x0062E900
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
       // retail sizeof 0x114 (Ego_r.pdb 0x12C)
public:
    CCombatActionBase(const CCombatActionBase& other);      // 0x0062F3B0
private:
    unsigned char _body[0x6c];
};

class CCreatureAction_DragonFlight : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual long GetAnimDelayTime() const;
    virtual bool IsToFaceTarget() const;
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void Initialise();
    virtual void FrameUpdate();
    virtual void PerformAction();
   // vtable 0x01288544
public:
    bool  FaceTarget;                                        // +0x114
    float TurnRate;                                          // +0x118
};

CCreatureActionBase* CCreatureAction_DragonFlight::Clone() const
{
    return new CCreatureAction_DragonFlight(*this);
}