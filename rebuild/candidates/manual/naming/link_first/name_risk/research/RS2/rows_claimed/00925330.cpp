// CCreatureAction_KrakenRiseUp::CCreatureAction_KrakenRiseUp(CThingCreatureBase*, CThing*) -- base CCombatActionBase(owner, target, 0, zeroed CSoundPair) then SetAnimationName("RISE_FROM_SURFACE")
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00925330, length 89 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30
// (the five-parameter base constructor), CCharString::CCharString(const char*, long) @ 0x0099EBF0 ("RISE_FROM_SURFACE"
// @ 0x012906D8, -1), CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0 (the manifest's
// "CTCInGameMenu::SetPDef" is a propagated label; every caller passes an animation name, see the landed
// 0x008C0520), CCharString::~CCharString @ 0x0099EAE0.
// Vtable 0x01290594 = `anonymous namespace'::CCreatureAction_KrakenRiseUp (rtti-vtables.tsv), so the manifest module CCombatAction_StabThing is a propagated label and wrong. Action code 0: VC reuses the pair's `xor eax,eax` for the pushed code and sinks the two zero stores below `push ecx ; push eax`.
// Shape: the vtable store is scheduled into the body between the string's argument pushes and its constructor
// call; the string is a named local so the setter argument is re-derived with `lea` (a bare temporary would
// reuse the constructor's eax). Engine header CCombatAction_StabThing.h is for the PDB build (base 0x12c v
// retail 0x114), so the layout is modelled locally.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;

class CThingCreatureBase;
class CThing;

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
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
    unsigned char _body[0x6c];
    CCombatActionBase(CThingCreatureBase* owner, CThing* target, long actionCode, const CSoundPair& sound);   // 0x00857F30
public:
    void SetCombatAnimation(const CCharString&);   // 0x008574D0
};

namespace {
struct CCreatureAction_KrakenRiseUp : CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsToFaceTargetAtStart() const;

    CCreatureAction_KrakenRiseUp(CThingCreatureBase* owner, CThing* target);
};

CCreatureAction_KrakenRiseUp::CCreatureAction_KrakenRiseUp(CThingCreatureBase* owner, CThing* target)
    : CCombatActionBase(owner, target, 0, CSoundPair())
{
    CCharString name("RISE_FROM_SURFACE", -1);
    SetCombatAnimation(name);
}
}
