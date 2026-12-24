// CCreatureAction_CastWillHealLifeSpell::CCreatureAction_CastWillHealLifeSpell(CThingCreatureBase*, CThing*, long) -- base CCombatActionBase(owner, 150, zeroed sound), Level, target set, animation "ST_CAST_HEAL" (or "ST_CAST_HEAL_SELF" without a target)
// Leaf: ??0CCreatureAction_CastWillHealLifeSpell@@QAE@PAVCThingCreatureBase@@PAVCThing@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BBD80, length 179 bytes (+ int3 padding), `ret 0Ch`. Vtable 0x0127CA4C.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030, CBaseIntelligentPointer ctor
// 0x00A01B10 / SetPItem 0x00A01B90 / GetPItem 0x00A01B50 / dtor 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C),
// CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0 ("ST_CAST_HEAL" @ 0x0127CA20 / "ST_CAST_HEAL_SELF" @ 0x0127CA30), SetAnimationName 0x008574D0.
// Shape: as the in-chunk CCreatureAction_CastWillEnflameSpell constructors 0x008BB450 / 0x008BB500: init-list Level, the base target
// pointer (+0xa8) assigned in the body from a converting temporary, then the scoped named animation string. The literal is chosen by
// a ternary on the target parameter written null-first (`mov eax,SELF ; je ; mov eax,HEAL`).
// Layout: Level at retail +0x114 (PDB +0x12c).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;
class CThingCreatureBase;
class CThing;


class CSoundPair { public:                             // two sound ids, zeroed by the inline constructor
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};

class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01238C6C
public:
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem(item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other) { SetPItem(other.GetPItem()); return *this; }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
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
    
    CIntelligentPointer<CThing> PTarget;           // +0xa8 (the combat action's target)
    unsigned char _padb0[0x114 - 0xb0];
    // NF123 (2026-11-20, q6404): creature by reference, Ego_r.pdb ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z (0x00858030; was PAV).
    CCombatActionBase(CThingCreatureBase& owner, long actionCode, const CSoundPair& sound);   // 0x00858030
public:
    void SetCombatAnimation(const CCharString&);   // 0x008574D0
};

class CCreatureAction_CastWillHealLifeSpell : public CCombatActionBase {   // vtable 0x0127CA4C
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
public:
    long Level;                                 // +0x114 (PDB +0x12c)
    CCreatureAction_CastWillHealLifeSpell(CThingCreatureBase* owner, CThing* target);
    CCreatureAction_CastWillHealLifeSpell(CThingCreatureBase* owner, CThing* target, long level);
};

CCreatureAction_CastWillHealLifeSpell::CCreatureAction_CastWillHealLifeSpell(CThingCreatureBase* owner, CThing* target, long level)
    : CCombatActionBase(*owner, 150, CSoundPair())
    , Level(level)
{
    PTarget = CIntelligentPointer<CThing>(target);
    {
        CCharString name(target == 0 ? "ST_CAST_HEAL_SELF" : "ST_CAST_HEAL");
        SetCombatAnimation(name);
    }
}