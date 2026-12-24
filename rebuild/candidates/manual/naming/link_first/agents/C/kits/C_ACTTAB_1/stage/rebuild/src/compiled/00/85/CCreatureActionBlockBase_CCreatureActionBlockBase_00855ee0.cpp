// Leaf: ??0CCreatureAction_BlockBase@@QAE@ABV0@@Z
// CCreatureAction_BlockBase::CCreatureAction_BlockBase(const CCreatureAction_BlockBase&) -- copy constructor: base CCombatActionBase(other), own vtable, BlowStrength and MovementDirection copied
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00855EE0, length 75 bytes.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0 (manifest).
// The manifest label "CQuickAccessItemButtonGuiDef::CQuickAccessItemButtonGuiDef" is propagated and rejected: the
// vtable stored is 0x01275F3C, CCreatureAction_BlockBase's (rtti-vtables.tsv), and the landed
// CCreatureAction_BlockRespond copy constructor (0x00855E80) calls this body as its base copy.
// Layout: PDB BlowStrength +0x12c, MovementDirection (C3DVector) +0x130 over a 0x12c-byte CCombatActionBase; the
// retail base is 0x114 bytes (engine/CCreatureAction_BlockBase.h exists but carries the PDB 0x13c layout and no
// copy constructor, so the class is modelled locally as in the landed BlockRespond copy).
// Shape: BlowStrength through eax, then C3DVector's memberwise copy constructor (one register per dword:
// ecx, edx, eax), `mov eax,esi` returns `this`.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/C3DVector.h"
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;

class CCombatActionBase : public CCreatureActionBase {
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

class CCreatureAction_BlockBase : public CCombatActionBase {   // vtable 0x01275F3C, retail sizeof 0x124
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsOverrideableByActionOfSamePriority() const;
    virtual bool IsToFaceTarget() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual void Initialise();
protected:
    virtual C3DVector GetNextPos() const;
public:
    long      BlowStrength;                     // +0x114
    C3DVector MovementDirection;                // +0x118
    CCreatureAction_BlockBase(const CCreatureAction_BlockBase& other);
};

CCreatureAction_BlockBase::CCreatureAction_BlockBase(const CCreatureAction_BlockBase& other)
    : CCombatActionBase(other)
    , BlowStrength(other.BlowStrength)
    , MovementDirection(other.MovementDirection)
{
}