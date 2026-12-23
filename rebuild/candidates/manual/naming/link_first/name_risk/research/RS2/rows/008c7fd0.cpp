// CCreatureAction_BanditKingThrowWeapons::CCreatureAction_BanditKingThrowWeapons(CThingCreatureBase&, CThingCreatureBase&) -- base CCreatureActionBase(owner, -1.0, 0.75, the owner's "BK_THROW_WEAPONS" animation, zeroed sound, 0, 0), then Target = the second argument
// Leaf: ??0CCreatureAction_BanditKingThrowWeapons@@QAE@AAVCThingCreatureBase@@0@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C7FD0, length 175 bytes (+ int3 padding). Vtable 0x0128193C (rtti-vtables.tsv);
// Target is a CIntelligentPointer<CThingCreatureBase> (vtable 0x0123E7D8) at retail +0xa8 (PDB +0xb4: the PDB base is 0xc larger).
// Callees: CCharString::CCharString 0x0099EBF0 / ::~CCharString 0x0099EAE0, the owner's animation lookup by name 0x006924B0
// (`__fastcall`), CCreatureActionBase::CCreatureActionBase 0x00693B30, CBaseIntelligentPointer ctor 0x00A01B10, SetPItem 0x00A01B90,
// GetPItem 0x00A01B50, ~CBaseIntelligentPointer 0x00A01C10.
// Shape: the literal's CCharString temporary is built before every other base argument (GOTCHAS); the member is default-constructed
// in the init list and assigned in the body from a converted temporary (`Target = CIntelligentPointer(target)`: temporary ctor,
// SetPItem, GetPItem, the member's SetPItem, temporary dtor) -- the temporary reuses the dead string slot.
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
class CCharString { public:                        // engine string (4 bytes: data pointer)
    void* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};

class CThingCreatureBase;
class CAnimationEntry;
class CBaseObject;

class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};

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
    CCreatureActionBase(CThingCreatureBase* owner, float a, float b, CAnimationEntry* animation, const CSoundPair& sound, long c, long d);   // 0x00693B30
};
CAnimationEntry* __fastcall GetAnimationEntry(CThingCreatureBase* owner, const CCharString& name);   // 0x006924B0

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

struct CIntelligentPointerCreature : CBaseIntelligentPointer {   // CIntelligentPointer<CThingCreatureBase>, vtable 0x0123E7D8
    virtual void v00();
    CIntelligentPointerCreature() : CBaseIntelligentPointer() { }
    CIntelligentPointerCreature(CThingCreatureBase* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    CIntelligentPointerCreature& operator=(const CIntelligentPointerCreature& other) { SetPItem(other.GetPItem()); return *this; }
};

class CCreatureAction_BanditKingThrowWeapons : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsToPerformActionOnStrike() const;
 public:   // vtable 0x0128193C
    CIntelligentPointerCreature Target;     // +0xa8 (PDB +0xb4)
    CCreatureAction_BanditKingThrowWeapons(CThingCreatureBase& owner, CThingCreatureBase& target);
};

CCreatureAction_BanditKingThrowWeapons::CCreatureAction_BanditKingThrowWeapons(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCreatureActionBase(&owner, -1.0f, 0.75f, GetAnimationEntry(&owner, "BK_THROW_WEAPONS"), CSoundPair(), 0, 0)
{
    Target = CIntelligentPointerCreature(&target);
}