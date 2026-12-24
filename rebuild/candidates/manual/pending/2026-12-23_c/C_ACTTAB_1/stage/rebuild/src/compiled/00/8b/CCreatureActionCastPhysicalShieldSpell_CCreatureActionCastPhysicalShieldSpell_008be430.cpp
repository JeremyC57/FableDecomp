// Leaf: ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@ABV0@@Z
// CCreatureAction_CastPhysicalShieldSpell::CCreatureAction_CastPhysicalShieldSpell(const CCreatureAction_CastPhysicalShieldSpell&) -- copy constructor: base CCombatActionBase(other), own vtable (0x0127BDCC), five members copied one register each
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BE430, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0
// Shape: the memberwise copy constructor (ImmediateCast, OneAnimCast, LevelToCast, TimeLimit, ShieldHealth -- the
// engine-header names, PDB +0x12c.., retail +0x114.. because retail CCombatActionBase is 0x114 bytes); ShieldHealth is a
// float in the PDB but retail moves it with an integer register, so it is modelled as a dword (a float copy would go
// through the FPU). `ret 4`: one argument.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;
class CCombatActionBase : public CCreatureActionBase {   // retail sizeof 0x114 (the PDB build is 0x12c)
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

class CCreatureAction_CastPhysicalShieldSpell : public CCombatActionBase {   // vtable 0x0127BDCC; sizeof 0x124
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
public:
    unsigned char ImmediateCast;            // +0x114 (bool)
    unsigned char OneAnimCast;              // +0x115 (bool)
    long          LevelToCast;              // +0x118
    long          TimeLimit;                // +0x11c
    long          ShieldHealth;             // +0x120 (float in the PDB; copied as a dword)
    CCreatureAction_CastPhysicalShieldSpell(const CCreatureAction_CastPhysicalShieldSpell& other);
};

CCreatureAction_CastPhysicalShieldSpell::CCreatureAction_CastPhysicalShieldSpell(const CCreatureAction_CastPhysicalShieldSpell& other)
    : CCombatActionBase(other)
    , ImmediateCast(other.ImmediateCast)
    , OneAnimCast(other.OneAnimCast)
    , LevelToCast(other.LevelToCast)
    , TimeLimit(other.TimeLimit)
    , ShieldHealth(other.ShieldHealth)
{
}