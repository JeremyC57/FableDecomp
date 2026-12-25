// Leaf: ??0CCreatureAction_RiseUp@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// CCreatureAction_RiseUp::CCreatureAction_RiseUp(CThingCreatureBase&, CThing&) -- base CCombatActionBase(owner, thing, 240, GetSoundPair(owner, null name)), animation "RISE_UP", target flag set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074DAC0, length 128 bytes. Vtable 0x01268C9C.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair(CThingCreatureBase*, const CCharString&) @ 0x008561A0
// (`__fastcall`, CSoundPair returned through the hidden pointer), CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long,
// const CSoundPair&) @ 0x00857F30, CCharString::~CCharString @ 0x0099EAE0, CCombatActionBase::SetCombatAnimation @ 0x008574D0.
// Shape: the landed ScorpionChargeStrike shape (0x008C4F50) with a null sound name (`push -1 ; push 0`: the 0 converts implicitly
// through the defaulted length) and action code 240 (0xF0); the name is a scoped named local; the flag byte at +0x114 is a body
// assignment after the name (1 here; the one-argument overload 0x008BD880 stores 0). The thing argument is loaded after the
// sound-pair call (`mov ecx,[esp+1Ch]`), as in the landed two-argument family.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_VT_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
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
public:
    virtual ~CCombatActionBase();                       // 0x0062E900
 public:                  // retail sizeof 0x114
    // NF123 (2026-11-20, q6403): Ego_r.pdb ?GetSoundPair@CCombatActionBase@@KI?AVCSoundPair@@ABVCThingCreatureBase@@ABVCCharString@@@Z
    //   (protected static __fastcall, 0x008561A0; engine/CCombatActionBase.h SOUNDCTOR); was a free GetSoundPair(CThingCreatureBase*, ...).
protected:
    static CSoundPair __fastcall GetSoundPair(const CThingCreatureBase& creature, const CCharString& name);   // 0x008561A0
public:
    unsigned char _body[0x6c];
    CCombatActionBase(CThingCreatureBase* owner, CThing* thing, long actionCode, const CSoundPair& sound);   // 0x00857F30
    void SetCombatAnimation(const CCharString& name);   // 0x008574D0
};
class CCreatureAction_RiseUp : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual void PerformAction();
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockable() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsToFaceTargetAtStart() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual bool IsOverrideableByActionOfSamePriority() const;
 public:   // vtable 0x01268C9C
    bool m_hasTarget;                       // +0x114 (descriptive: 1 here, 0 from the one-argument overload)
    CCreatureAction_RiseUp(CThingCreatureBase& owner, CThing& thing);
};

CCreatureAction_RiseUp::CCreatureAction_RiseUp(CThingCreatureBase& owner, CThing& thing)
    : CCombatActionBase(&owner, &thing, 240, GetSoundPair(owner, 0))
{
    {
        CCharString name("RISE_UP", -1);
        SetCombatAnimation(name);
    }
    m_hasTarget = true;
}