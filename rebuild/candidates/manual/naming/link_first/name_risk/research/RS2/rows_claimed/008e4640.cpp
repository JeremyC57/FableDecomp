// CCreatureAction_ScorpionTailPlunge::CCreatureAction_ScorpionTailPlunge(CThingCreatureBase&, CThingCreatureBase&) -- base CCombatActionBase(owner, target, 150, GetSoundPair(owner, "SWORD_SWING")), own vtable (0x01286494), then SetCombatAnimation("TAIL_PLUNGE")
// Label: the manifest row says CCreatureAction_BriarRoseShotFarInto (propagated); the stored vtable 0x01286494 is CCreatureAction_ScorpionTailPlunge (rtti-vtables.tsv).
// Leaf: ??0CCreatureAction_ScorpionTailPlunge@@QAE@AAVCThingCreatureBase@@0@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb; owner and target are CThingCreatureBase references (were CThingCreatureBase* /
//   CThing*, forwarded only; R489-3). No engine header declares the class (NF533-1). The target reaches the
//   base ctor's CThing* parameter through a reinterpret_cast (CThingCreatureBase derives from CThing at offset 0; the types stay
//   forward-declared, as HEAD's model). Was
//   ??0CCreatureAction_ScorpionTailPlunge@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E4640, length 124 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (twice), GetSoundPair @ 0x008561A0 (`__fastcall`: ecx hidden
// result, edx owner; the name on the stack), CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&)
// @ 0x00857F30, CCharString::~CCharString @ 0x0099EAE0 (twice), CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0.
// Shape: both names are IMPLICIT conversion temporaries (`push -1 ; push offset`, re-addressed with `lea` for the use): the
// sound name is built before the owner load and dies after the base constructor; the vtable store is scheduled between the
// second temporary's pushes and its constructor call, the animation name dies after SetCombatAnimation. `ret 8`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;
class CThingCreatureBase;
class CThing;


class CSoundPair { public:                         // a user constructor makes the 8-byte result return through the hidden pointer
    long FirstSound;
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
 public:                  // retail sizeof 0x114
    // NF123 (2026-11-20, q6403): Ego_r.pdb ?GetSoundPair@CCombatActionBase@@KI?AVCSoundPair@@ABVCThingCreatureBase@@ABVCCharString@@@Z
    //   (protected static __fastcall, 0x008561A0; engine/CCombatActionBase.h SOUNDCTOR); was a free GetSoundPair(CThingCreatureBase*, ...).
protected:
    static CSoundPair __fastcall GetSoundPair(const CThingCreatureBase& creature, const CCharString& name);   // 0x008561A0
public:
    unsigned char _body[0x6c];
    CCombatActionBase(CThingCreatureBase* owner, CThing* target, long actionCode, const CSoundPair& sound);   // 0x00857F30
    void SetCombatAnimation(const CCharString& name);   // 0x008574D0
};

class CCreatureAction_ScorpionTailPlunge : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void FinishAction();
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x01286494
    CCreatureAction_ScorpionTailPlunge(CThingCreatureBase& owner, CThingCreatureBase& target);
};

CCreatureAction_ScorpionTailPlunge::CCreatureAction_ScorpionTailPlunge(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCombatActionBase(&owner, reinterpret_cast<CThing*>(&target), 150, GetSoundPair(owner, "SWORD_SWING"))
{
    SetCombatAnimation("TAIL_PLUNGE");
}