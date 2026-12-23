// CCreatureAction_ShopkeeperGetOut::CCreatureAction_ShopkeeperGetOut(CThingCreatureBase*, CTCShop*, const C3DVector&, const CRightHandedSet&, long) -- base CCreatureActionBase(owner, -1.0, 1.0, the owner's GET_OUT animation, zeroed CSoundPair, 0, 0), then TCShop, Goods, Pos and RHSet
// Leaf: ??0CCreatureAction_ShopkeeperGetOut@@QAE@AAVCThingCreatureBase@@PAVCTCShop@@ABVC3DVector@@ABVCRightHandedSet@@J@Z
// Name fix (NF34, 2026-11-16): Ego_r.pdb + FableWin.pdb take the owner by reference (??0..@@QAE@AAVCThingCreatureBase@@PAVCTCShop@@..@Z); callee declarations unchanged.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00842C70, length 206 bytes (+ int3 padding), `ret 14h`. Vtable 0x01273FCC.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, the animation lookup by name @ 0x006924B0
// (`__fastcall`: ecx owner, edx the name), CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, float, float,
// const CAnimationEntry&, const CSoundPair&, long, long) @ 0x00693B30, CCharString::~CCharString @ 0x0099EAE0.
// Shape: as CCreatureAction_SendMessage (0x00982210): the literal converts implicitly to a CCharString temporary built
// first; the init-list members after the vtable store in declaration order, the vector and the right-handed set copied
// dword by dword through their memberwise copy constructors.
// Layout: Ego_r.pdb TCShop +0xb4, Goods +0xb8, Pos +0xbc, RHSet +0xc8 (0x18 bytes); retail CCreatureActionBase is 0xa8,
// so they sit 12 bytes lower (+0xa8 / +0xac / +0xb0 / +0xbc).
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
class CThingCreatureBase;
class CTCShop;
class CAnimationEntry;

class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};

class CSoundPair { public:
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};

const CAnimationEntry& __fastcall GetAnimationFromName(CThingCreatureBase* owner, const CCharString& name);   // 0x006924B0

class CCreatureActionBase : public CBaseObject {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CCreatureActionBase();
    virtual void EditUpdate(float);
    virtual void PerformAction() = 0;
    virtual void FinishAction();
    virtual bool IsPlayingAnimation() const;
    virtual long GetAnimDelayTime() const;
    virtual long GetAnimationIndex() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual long GetAnimationTransitionOutTime() const;
    virtual unsigned long GetAnimExtraFlags() const;
    virtual CCreatureActionBase *Clone() const = 0;
    virtual void Initialise();
    virtual bool IsStrikeEvent(long) const;
    virtual bool IsStrikeEventActive() const;
    virtual bool IsStrikeAction() const;
    virtual bool IsPartOfComboChain() const;
    virtual bool IsStrikeEventFinishedBeingActive() const;
    virtual bool IsVitalStrike() const;
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockCounter() const;
    virtual bool IsMeleeFlourish() const;
    virtual bool IsActionWithStrikeEventHelperName() const;
    virtual CCharString GetStrikeEventHelperName() const;
    virtual bool IsOverrideableByActionOfSamePriority() const;
    virtual void OnFrameUpdate(float);
    virtual bool IsQueuable() const;
    virtual bool IsActionReadyForInterruption() const;
    virtual bool IsActionReadyForInterruptionByMovement(const C3DVector &) const;
    virtual bool IsBlockable() const;
    virtual bool IsAffectedByHaste() const;
    virtual bool IsAffectedByHeroStats() const;
    virtual bool IsPhysicsPushableByHero() const;
    virtual bool IsAlwaysPhysicsPushableBySelfAvoidance() const;
    virtual bool IsAlwaysUseAnimationMovement() const;
    virtual bool IsClearingMovementVector() const;
    virtual bool IsToHaveEmptyHands() const;
    virtual bool IsToReplaceItemIfRemoved() const;
    virtual bool IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const;
    virtual bool IsPreventingQuickAccessItemUsage() const;
    virtual void SetHitter(const CThing &);
    virtual void SetHitDirection(C3DVector);
    virtual void SetHitPosition(C3DVector);
    virtual CTCWeaponTrail *GetWeaponTrailUsedInStrikeAction(long &) const;
    virtual float GetTotalTimeSeconds() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsToCauseRecoil() const;
    virtual bool IsAbleToBeAttacked() const;
    virtual bool IsPlayHitResponse() const;
    virtual bool IsPreventingNormalMovement() const;
    virtual bool IsPreventingLookTurning() const;
    virtual void OnBlowBlocked(bool);
    virtual void OnFollowUpActionFailedToAdd();
    virtual void UpdateActionRunningTime();
    virtual bool IsDecapitatingAttack() const;
    virtual bool PreventSneaking() const;
protected:
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsUsingForcedMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void UpdateActionMoveToPos();
    virtual void InitialiseActionMovement();
    virtual float GetFrameUpdateTime() const;
    virtual float GetActionSpeedParameter() const;
    virtual float GetActionStartRunningTimeSeconds() const;
    virtual bool OverrideFaceWithDefault() const;
    virtual bool AllowsCombinationAnims() const;
    virtual bool CanAnimationTransitionOut() const;
    virtual void OnAnimationLoaded();
    virtual bool WaitForMeshToLoad() const;
 public:                // retail sizeof 0xa8
    unsigned char _body[0xa0];
    CCreatureActionBase(CThingCreatureBase* owner, float a, float b, const CAnimationEntry& animation, const CSoundPair& sound, long c, long d);   // 0x00693B30
};

#include "engine/C3DVector.h"

class CRightHandedSet { public:                    // 0x18 bytes: two vectors
    C3DVector Up;
    C3DVector Forward;
};

class CCreatureAction_ShopkeeperGetOut : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x01273FCC
    CTCShop*        TCShop;                 // +0xa8 (PDB +0xb4)
    long            Goods;                  // +0xac (PDB +0xb8)
    C3DVector       Pos;                    // +0xb0 (PDB +0xbc)
    CRightHandedSet RHSet;                  // +0xbc (PDB +0xc8)
    CCreatureAction_ShopkeeperGetOut(CThingCreatureBase& owner, CTCShop* shop, const C3DVector& pos, const CRightHandedSet& rhSet, long goods);
};

CCreatureAction_ShopkeeperGetOut::CCreatureAction_ShopkeeperGetOut(CThingCreatureBase& owner, CTCShop* shop, const C3DVector& pos, const CRightHandedSet& rhSet, long goods)
    : CCreatureActionBase(&owner, -1.0f, 1.0f, GetAnimationFromName(&owner, "GET_OUT"), CSoundPair(), 0, 0)
    , TCShop(shop)
    , Goods(goods)
    , Pos(pos)
    , RHSet(rhSet)
{
}