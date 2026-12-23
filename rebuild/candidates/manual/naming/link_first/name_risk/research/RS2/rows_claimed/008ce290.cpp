// CCreatureAction_CastBattleCharge::CCreatureAction_CastBattleCharge(CThingCreatureBase&, CThing&, bool, long) -- base CCombatActionBase(owner, target, 150, zeroed CSoundPair), Level from the argument, own vtable (0x0128439C), Override cleared, IsZTargetting from the argument
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CE290, length 96 bytes.
// Leaf: ??0CCreatureAction_CastBattleCharge@@QAE@AAVCThingCreatureBase@@AAVCThing@@_NJ@Z
// NF123 (2026-11-20, q5015 + q6404): in-place respell of this row's own models: the constructor takes the creature and the target by
//   reference (Ego_r.pdb 0x00905760 + FableWin.pdb 0x029F96F0 ??0CCreatureAction_CastBattleCharge@@QAE@AAVCThingCreatureBase@@AAVCThing@@_NJ@Z;
//   the landed caller 0x0072C9C0 binds it), and so does the base constructor 0x00858030 (declared, not called here). Was PAV / PAV / J J.
//   The base constructor 0x00857F30 keeps its landed PAV/PAV binding (its own fix is a separate catalog name), hence &owner, &target.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30
// Shape: init-list members in declaration order (Override, Level, IsZTargetting); the scheduler hoists the Level store
// (loaded from its argument slot) above the vtable store and keeps the two byte stores after it. `ret 10h`: four arguments.
// The retail layout is byte-packed (bool members followed by unaligned dwords/vectors: +0x115, +0x125...), as the
// PDB-derived engine headers also declare (#pragma pack(push, 1)); the pragma here reproduces that real layout.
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
 public:                  // retail sizeof 0x114 (the PDB build is 0x12c: three containers are 4 bytes wider there)
    unsigned char _body[0x6c];
    CCombatActionBase(long actionCode);                                                                         // 0x00857E40
    CCombatActionBase(CThingCreatureBase& owner, long actionCode, const CSoundPair& sound);                     // 0x00858030
    CCombatActionBase(CThingCreatureBase* owner, CThing* target, long actionCode, const CSoundPair& sound);     // 0x00857F30
};

#pragma pack(push, 1)
class CCreatureAction_CastBattleCharge : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x0128439C; retail sizeof 0x130
    unsigned char Override;                 // +0x114 (engine header: bool at PDB +0x12c)
    unsigned char Dir[12];                  // +0x115 C3DVector (PDB +0x12d), untouched by these constructors
    unsigned char _pad121[3];               // +0x121
    float         Distance;                 // +0x124 (PDB +0x13c), untouched
    long          Level;                    // +0x128 (PDB +0x140)
    unsigned char IsZTargetting;            // +0x12c (PDB +0x144)
    unsigned char _pad12d[3];               // +0x12d
    CCreatureAction_CastBattleCharge();
    CCreatureAction_CastBattleCharge(CThingCreatureBase& owner, long level);
    CCreatureAction_CastBattleCharge(CThingCreatureBase& owner, CThing& target, bool isZTargetting, long level);
};
#pragma pack(pop)

CCreatureAction_CastBattleCharge::CCreatureAction_CastBattleCharge(CThingCreatureBase& owner, CThing& target, bool isZTargetting, long level)
    : CCombatActionBase(&owner, &target, 150, CSoundPair())
    , Override(0)
    , Level(level)
    , IsZTargetting(isZTargetting)
{
}