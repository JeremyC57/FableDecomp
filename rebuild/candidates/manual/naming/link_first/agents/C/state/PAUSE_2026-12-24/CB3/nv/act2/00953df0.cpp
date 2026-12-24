// CCreatureAction_DragonBurninateInto::CCreatureAction_DragonBurninateInto(const CCreatureAction_DragonBurninateInto&) -- copy constructor: base CCombatActionBase(other), own vtable, then the burn path fields member by member
// Leaf: ??0CCreatureAction_DragonBurninateInto@@QAE@ABV0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953DF0, length 177 bytes (+ int3 padding), `ret 4`. Vtable 0x01294374. Called by the
// landed Clone 0x00953DC0.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) 0x0062F3B0, std::vector<C3DVector> copy constructor 0x006F0810.
// Shape: `other` rides in edi; the vtable store follows the base copy, then the members in declaration order through rotating
// registers (as the landed CCreatureAction_CastAssassinRush copy constructor 0x008CEF50).
// Layout: PDB header + 0x18 = retail offsets.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;
class CThingCreatureBase;

class CSoundPair { public:                             // two sound ids (user ctor: returned through a hidden pointer)
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};
CSoundPair __fastcall GetSoundPair(CThingCreatureBase* creature, const CCharString& name);   // 0x008561A0

#include "engine/C3DVector.h"
struct CVectorC3DVector {                       // std::vector<C3DVector> (retail 12 bytes)
    C3DVector* _First;
    C3DVector* _Last;
    C3DVector* _End;
    CVectorC3DVector(const CVectorC3DVector& other);   // 0x006F0810 (out-of-line copy constructor)
};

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
    CCombatActionBase(CThingCreatureBase* owner, long actionCode, const CSoundPair& sound);   // 0x00858030
    CCombatActionBase(const CCombatActionBase& other);                                        // 0x0062F3B0
};

class CCreatureAction_DragonBurninateInto : public CCombatActionBase {   // vtable 0x01294374; retail sizeof 0x14c
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsUsingAnimationMovement() const;
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
public:
    C3DVector        PreviousPoint;             // +0x114 (PDB +0x12c)
    CVectorC3DVector MovementPoints;            // +0x120 (PDB +0x138)
    float            BurnStart;                 // +0x12c (PDB +0x148)
    float            BurnStop;                  // +0x130 (PDB +0x14c)
    C3DVector        FlameStartPos;             // +0x134 (PDB +0x150)
    C3DVector        FlameEndPos;               // +0x140 (PDB +0x15c)
    CCreatureAction_DragonBurninateInto(CThingCreatureBase* owner, const CVectorC3DVector& movementPoints, const C3DVector& previousPoint,
                                        float burnStart, float burnStop, const C3DVector& flameStartPos, const C3DVector& flameEndPos);
    CCreatureAction_DragonBurninateInto(const CCreatureAction_DragonBurninateInto& other);
};

CCreatureAction_DragonBurninateInto::CCreatureAction_DragonBurninateInto(const CCreatureAction_DragonBurninateInto& other)
    : CCombatActionBase(other)
    , PreviousPoint(other.PreviousPoint)
    , MovementPoints(other.MovementPoints)
    , BurnStart(other.BurnStart)
    , BurnStop(other.BurnStop)
    , FlameStartPos(other.FlameStartPos)
    , FlameEndPos(other.FlameEndPos)
{
}