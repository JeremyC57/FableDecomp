// CCreatureAction_CastAssassinRush::CCreatureAction_CastAssassinRush(const CCreatureAction_CastAssassinRush&) -- copy constructor: base CCombatActionBase(other), own vtable (0x01284254), then Override, Dir, Distance, Level, the add-ref'd FinalAction counted pointer, UseCollision and IsZTargetting copied member by member
// Leaf: ??0CCreatureAction_CastAssassinRush@@QAE@ABV0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CEF50, length 153 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0.
// Shape: `other` rides in edi and is pushed for the out-of-line base copy constructor; the vtable store comes first, then the
// members in declaration order through rotating registers: the byte, the three direction words (C3DVector's memberwise user
// copy constructor), Distance, Level, then FinalAction (CCountedPointer<CCreatureActionBase>: Data copied, Info copied and
// its count block add-ref'd in place with `inc dword ptr [eax]` when non-null -- the landed 0x009775F0 family), and the two
// trailing bytes (the second stored after `pop edi`). `ret 4`.
// Layout: byte-packed as the PDB header (CCreatureAction_CastAssassinRush.h: Override +0x12c .. IsZTargetting +0x14d -- 24
// bytes high, the retail CCombatActionBase being 0x114 bytes), so `this` is modelled locally under #pragma pack(1) at
// +0x114 / +0x115 / +0x124 / +0x128 / +0x12c / +0x134 / +0x135.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
class CCreatureActionBase;

#include "engine/CCountedPointer.h"                 // CCountedPointer<CCreatureActionBase> (Data +0, Info +4): copied with its count add-ref'd

#include "engine/C3DVector.h"
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;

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

#pragma pack(push, 1)
class CCreatureAction_CastAssassinRush : public CCombatActionBase {   // vtable 0x01284254; retail sizeof 0x138
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
public:
    bool          Override;                 // +0x114 (PDB +0x12c)
    C3DVector     Dir;                      // +0x115 (PDB +0x12d), unaligned
    unsigned char _pad121[3];               // +0x121
    float         Distance;                 // +0x124 (PDB +0x13c)
    long          Level;                    // +0x128 (PDB +0x140)
    CCountedPointer<CCreatureActionBase> FinalAction;   // +0x12c (PDB +0x144)
    bool          UseCollision;             // +0x134 (PDB +0x14c)
    bool          IsZTargetting;            // +0x135 (PDB +0x14d)
    unsigned char _pad136[2];               // +0x136
    CCreatureAction_CastAssassinRush(const CCreatureAction_CastAssassinRush& other);
};
#pragma pack(pop)

CCreatureAction_CastAssassinRush::CCreatureAction_CastAssassinRush(const CCreatureAction_CastAssassinRush& other)
    : CCombatActionBase(other)
    , Override(other.Override)
    , Dir(other.Dir)
    , Distance(other.Distance)
    , Level(other.Level)
    , FinalAction(other.FinalAction)
    , UseCollision(other.UseCollision)
    , IsZTargetting(other.IsZTargetting)
{
}