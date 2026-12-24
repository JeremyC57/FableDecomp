// Leaf: ??0CCreatureAction_ScorpionChargeInto@@QAE@ABV0@@Z
// CCreatureAction_ScorpionChargeInto::CCreatureAction_ScorpionChargeInto(const CCreatureAction_ScorpionChargeInto&) -- copy constructor: base CCombatActionBase(other), own vtable (0x01280ED4), ChargeDistance copied, PTarget copy-constructed via GetPItem/SetPItem
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C5D40, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (the inline
// CIntelligentPointer copy constructor, as in the landed 0x008C3D10 shape; its vtable 0x01238C6C)
// Shape: the implicit memberwise copy: base copy out of line, vtable, the ChargeDistance dword (a float copied with
// a plain `mov`), then the pointer member's inline copy constructor (its address in edi). ChargeDistance is the
// engine-header name (PDB +0x12c -> retail +0x114). The manifest label "CCreatureAction_BanditKingStuck" is
// rejected: the vtable stored is CCreatureAction_ScorpionChargeInto's (rtti-vtables.tsv).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;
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

class CThing;
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {         // vtable 0x01238C6C
public:
    CIntelligentPointer() : CBaseIntelligentPointer() { }
    CIntelligentPointer(CBaseObject* item) : CBaseIntelligentPointer() { SetPItem(item); }
    CIntelligentPointer(const CIntelligentPointer& other) : CBaseIntelligentPointer() { SetPItem(other.GetPItem()); }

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
    unsigned char _body[0x6c];
    CCombatActionBase(const CCombatActionBase& other);   // 0x0062F3B0
};

class CCreatureAction_ScorpionChargeInto : public CCombatActionBase {   // vtable 0x01280ED4; retail sizeof 0x120
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsBlockable() const;
    virtual bool IsToFaceMovementDirection() const;
    virtual void FinishAction();
    virtual void Initialise();
    virtual bool IsToRetainSafeDistance() const;
    virtual CCreatureActionBase *Clone() const;
public:
    float               ChargeDistance;     // +0x114
    CIntelligentPointer<CThing> PTarget;            // +0x118 CIntelligentPointer<CThing>
    CCreatureAction_ScorpionChargeInto(const CCreatureAction_ScorpionChargeInto& other);
};

CCreatureAction_ScorpionChargeInto::CCreatureAction_ScorpionChargeInto(const CCreatureAction_ScorpionChargeInto& other)
    : CCombatActionBase(other)
    , ChargeDistance(other.ChargeDistance)
    , PTarget(other.PTarget)
{
}