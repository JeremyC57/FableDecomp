// CCreatureAction_CastAssassinRush::CCreatureAction_CastAssassinRush(CThingCreatureBase*, CThing*, bool, long, CCountedPointer<CCreatureActionBase>) -- targeted form: base CCombatActionBase(owner, target, 150, zeroed sound), Override clear, Level, FinalAction, IsZTargetting; animation "ST_CAST_ASSASSIN_RUSH"
// Leaf: ??0CCreatureAction_CastAssassinRush@@QAE@AAVCThingCreatureBase@@AAVCThing@@_NJV?$CCountedPointer@VCCreatureActionBase@@@@@Z
// Name fix (PLAN3 S2_08, Ego_r.pdb + FableWin.pdb ??0CCreatureAction_CastAssassinRush@@QAE@AAVCThingCreatureBase@@AAVCThing@@_NJV?$CCountedPointer@VCCreatureActionBase@@@@@Z,
//   as 0x0072CAA0 binds it): the creature (and target) by reference, the final action as the shared CCountedPointer<CCreatureActionBase>
//   by value (was pointers and the local CCountedPointer<CCreatureActionBase> stand-in with its own count block; same code).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CE040, length 179 bytes (+ int3 padding), `ret 18h`. Vtable 0x01284254.
// Callees: the CCombatActionBase constructor (0x00858030 owner form / 0x00857F30 owner+target form), CCharString ctor 0x0099EBF0 /
// dtor 0x0099EAE0 ("ST_CAST_ASSASSIN_RUSH" @ 0x01284238), SetAnimationName 0x008574D0, operator delete 0x00BFE9BC (the by-value
// FinalAction's count block when its last reference goes).
// Shape: init-list members in declaration order (Override, Dir, Distance, Level, FinalAction copy -- `inc [Info]` when non-null --,
// UseCollision, IsZTargetting); the scoped named animation string; the by-value CCountedPointer<CCreatureActionBase> parameter is
// destroyed by the callee at the end (dec, destroy through the block's pointer-to-member, delete the block).
// Layout: byte-packed like the landed copy constructor 0x008CEF50 (PDB header + 0x18 = retail offsets in the comments).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
class CThingCreatureBase;
class CThing;
class CCreatureActionBase;
void __cdecl operator delete(void* block);  // 0x00BFE9BC

#include "engine/CCountedPointer.h"                 // CCountedPointer<CCreatureActionBase> (Data +0, Info +4), passed by value

#include "engine/C3DVector.h"
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;


class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor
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
    unsigned char _body[0x6c];
    CCombatActionBase(CThingCreatureBase* owner, long actionCode, const CSoundPair& sound);                     // 0x00858030
    CCombatActionBase(CThingCreatureBase* owner, CThing* target, long actionCode, const CSoundPair& sound);     // 0x00857F30
public:
    void SetCombatAnimation(const CCharString&);   // 0x008574D0
};

#pragma pack(push, 1)
class CCreatureAction_CastAssassinRush : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x01284254; retail sizeof 0x138
    bool          Override;                 // +0x114 (PDB +0x12c)
    C3DVector     Dir;                      // +0x115 (PDB +0x12d), unaligned
    unsigned char _pad121[3];               // +0x121
    float         Distance;                 // +0x124 (PDB +0x13c)
    long          Level;                    // +0x128 (PDB +0x140)
    CCountedPointer<CCreatureActionBase> FinalAction;   // +0x12c (PDB +0x144)
    bool          UseCollision;             // +0x134 (PDB +0x14c)
    bool          IsZTargetting;            // +0x135 (PDB +0x14d)
    unsigned char _pad136[2];               // +0x136
    CCreatureAction_CastAssassinRush(CThingCreatureBase& owner, CThing& target, bool isZTargetting, long level, CCountedPointer<CCreatureActionBase> finalAction);
    CCreatureAction_CastAssassinRush(CThingCreatureBase* owner, long level, CCountedPointer<CCreatureActionBase> finalAction);
    CCreatureAction_CastAssassinRush(CThingCreatureBase* owner, const C3DVector& dir, float distance, bool useCollision, long level, CCountedPointer<CCreatureActionBase> finalAction);
};
#pragma pack(pop)

CCreatureAction_CastAssassinRush::CCreatureAction_CastAssassinRush(CThingCreatureBase& owner, CThing& target, bool isZTargetting, long level, CCountedPointer<CCreatureActionBase> finalAction)
    : CCombatActionBase(&owner, &target, 150, CSoundPair())
    , Override(false)
    , Level(level)
    , FinalAction(finalAction)
    , IsZTargetting(isZTargetting)
{
    {
        CCharString name("ST_CAST_ASSASSIN_RUSH");
        SetCombatAnimation(name);
    }
}