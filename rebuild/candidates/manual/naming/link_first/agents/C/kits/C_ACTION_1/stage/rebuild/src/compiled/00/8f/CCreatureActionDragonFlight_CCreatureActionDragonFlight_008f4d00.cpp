// Leaf: ??0CCreatureAction_DragonFlight@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z
// CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase&, CThing&, const CCharString&) -- base CCombatActionBase(owner, target, 150, zeroed CSoundPair), FaceTarget set, TurnRate cleared, own vtable, then the animation name handed to the base setter
// Name: Ego_r.pdb and FableWin.pdb, ??0CCreatureAction_DragonFlight@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z (references; the base call keeps its landed declaration).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F4D00, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase @ 0x00857F30, CCombatActionBase::SetCombatAnimation @ 0x008574D0 (propagated
// manifest label "CTCInGameMenu::SetPDef"; every call site of the landed family passes an animation name).
// Vtable 0x01288544 (rtti-vtables.tsv; the manifest's class label was propagated from another body). Retail CCombatActionBase is 0x114 bytes (PDB 0x12c), so this class's
// members sit at +0x114.. (PDB +0x12c..) and `this` is modelled locally; member names are the Ego_r.pdb names.
// All zero stores are immediates here (no zero register: the compiler's cost model with one zero after the call). `ret 0Ch`: three arguments.
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_VT_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;

class CThingCreatureBase;
class CThing;

class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor (the register-zeroed
    long FirstSound;                        //   stack stores before the base call: an embedded object's inline ctor)
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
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
public:
    virtual ~CCombatActionBase();                       // 0x0062E900
 public:                  // retail sizeof 0x114 (the PDB build is 0x12c: its containers are 4 bytes wider there)
    unsigned char _body[0x6c];
    CCombatActionBase(CThingCreatureBase* owner, long actionCode, const CSoundPair& sound);                     // 0x00858030
    CCombatActionBase(CThingCreatureBase* owner, CThing* target, long actionCode, const CSoundPair& sound);     // 0x00857F30
public:
    void SetCombatAnimation(const CCharString&);   // 0x008574D0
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
 public:   // vtable 0x01288544
    unsigned char FaceTarget;               // +0x114 (PDB +0x12c, bool)
    float         TurnRate;                 // +0x118 (PDB +0x130)
    CCreatureAction_DragonFlight(CThingCreatureBase& owner, CThing& target, const CCharString& animName);
};

CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase& owner, CThing& target, const CCharString& animName)
    : CCombatActionBase(&owner, &target, 150, CSoundPair())
    , FaceTarget(1)
    , TurnRate(0)
{
    SetCombatAnimation(animName);
}