// CCreatureAction_FinishFireballSpell::CCreatureAction_FinishFireballSpell(CThingCreatureBase&, CThing&) -- base CCombatActionBase(owner, target, 145, zeroed CSoundPair), own vtable, then SetAnims()
// Leaf: ??0CCreatureAction_FinishFireballSpell@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BCE50, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30,
// CCreatureAction_FinishFireballSpell::SetAnims @ 0x008BAB70 (non-virtual member, called on `this` after the vtable store).
// Vtable 0x0127E1FC (rtti-vtables.tsv); the class adds no data. `ret 8`: two arguments (action code 0x91 = 145).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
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
 public:                  // retail sizeof 0x114 (PDB 0x12c)
    unsigned char _body[0x6c];
    CCombatActionBase(CThingCreatureBase* owner, long actionCode, const CSoundPair& sound);                     // 0x00858030
    CCombatActionBase(CThingCreatureBase* owner, CThing* target, long actionCode, const CSoundPair& sound);     // 0x00857F30
};

class CCreatureAction_FinishFireballSpell : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual void FinishAction();
    virtual bool IsToFaceTargetAtStart() const;
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x0127E1FC; adds no data (sizeof 0x114, PDB 0x12c)
    CCreatureAction_FinishFireballSpell(CThingCreatureBase& owner);                   // 0x008BCE10
    CCreatureAction_FinishFireballSpell(CThingCreatureBase& owner, CThing& target);   // Ego_r / FableWin signatures (references; plan 3 kit S2_07)
    private:
    void SetAnims();
    public:
                        // 0x008BAB70 (manifest, unique to this class)
};

CCreatureAction_FinishFireballSpell::CCreatureAction_FinishFireballSpell(CThingCreatureBase& owner, CThing& target)
    : CCombatActionBase(&owner, &target, 145, CSoundPair())
{
    SetAnims();
}