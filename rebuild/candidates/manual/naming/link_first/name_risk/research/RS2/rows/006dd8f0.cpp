// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x006DF730 ??0CCreatureAction_ShowTrophy@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@J@Z (was ??0CCreatureAction_ShowTrophy@@QAE@PAVCThing@@0ABVCCharString@@J@Z)
// CCreatureAction_UnsheatheToShowToSheatheTrophy::FinishAction() -- base (unsheathe) FinishAction, then hand the creature a temporary CCreatureAction_ShowToSheatheTrophy(creature, Trophy, ShowAnimName) as its current action
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006DD8F0, length 132 bytes.
// Callees: CCreatureAction_UnsheatheItemFromInventory::FinishAction @ 0x0069FC40 (direct base call), CBaseIntelligentPointer::
// GetPItem @ 0x00A01B50 (PCreature at +8 twice, Trophy at +0xbc), CCreatureAction_ShowTrophy::CCreatureAction_ShowTrophy(
// CThingCreatureBase*, CThing*, const CCharString&, long) @ 0x006DF730, CThingCreatureBase::SetCurrentAction @ 0x006644F0,
// CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (twice), CCreatureActionBase::~CCreatureActionBase @ 0x00693EF0
// (manifest "CPhysicsMeshInfo::~CPhysicsMeshInfo" is propagated).
// Shape: the creature is fetched into a named local BEFORE the trophy (VC would otherwise evaluate the right-hand argument
// first); the 0xc0-byte temporary's inline constructor adds the ShowToSheatheTrophy vtable 0x0125F9F4 after the
// out-of-line ShowTrophy constructor (action code 1001); its implicit destructor destroys PEmitter (+0xb5, packed after the
// PostedDeed byte) and PTrophyBeingShown (+0xa8) through the out-of-line CBaseIntelligentPointer destructor, then the base.
// Retail layouts are 0xc below Ego_r.pdb (CCreatureActionBase 0xa8): ShowAnimName +0xb8, Trophy +0xbc; modelled locally.
// Name fix (agentNF6 2026-11-10): CThingCreatureBase::SetCurrentAction 0x006644F0 is ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z (Ego_r.pdb / FableWin.pdb): a CThingCreatureBase member, bool, the action by const reference.
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
class CBaseObject;
class CThing;
class CCreatureActionBase;

class CCharString { public:
    void* m_pData;
};

struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                        // +4
    CBaseObject* GetPItem() const;               // 0x00A01B50
    virtual ~CBaseIntelligentPointer();             // 0x00A01C10
};
struct CIntelligentPointer : CBaseIntelligentPointer {   // CIntelligentPointer<CThing>
};

class CThing { public:
};
class CThingCreatureBase : public CThing { public:          // Ego_r.pdb / FableWin.pdb: SetCurrentAction is a CThingCreatureBase member
    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0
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
                    // +0x04
    CBaseIntelligentPointer PCreature;      // +0x08 CIntelligentPointer<CThingCreatureBase>
    unsigned char _pad10[0xa8 - 0x10];      // +0x10
};

#pragma pack(push, 1)
class CCreatureAction_ShowTrophy : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
 public:   // retail sizeof 0xc0
    CIntelligentPointer PTrophyBeingShown;  // +0xa8
    unsigned long ShowingTrophyDeedHandle;  // +0xb0
    bool PostedDeed;                        // +0xb4
    CIntelligentPointer PEmitter;           // +0xb5 (unaligned in retail and in the PDB)
    unsigned char _pad_bd[3];
    CCreatureAction_ShowTrophy(CThingCreatureBase& creature, CThing& trophy, const CCharString& animName, long actionCode);   // 0x006DF730
};
#pragma pack(pop)

class CCreatureAction_ShowToSheatheTrophy : public CCreatureAction_ShowTrophy {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x0125F9F4
    CCreatureAction_ShowToSheatheTrophy(CThing* creature, CThing* trophy, const CCharString& animName)
        : CCreatureAction_ShowTrophy(*reinterpret_cast<CThingCreatureBase*>(creature), *trophy, animName, 1001)
    {
    }
};

class CCreatureAction_UnsheatheItemFromInventory : public CCreatureActionBase { public:
    unsigned char _pad_a8[0xb8 - 0xa8];     // PUnsheatheItem +0xa8, PFollowUpAction +0xb0
    virtual void FinishAction();                    // 0x0069FC40
};

class CCreatureAction_UnsheatheToShowToSheatheTrophy : public CCreatureAction_UnsheatheItemFromInventory { public:
    CCharString ShowAnimName;               // +0xb8
    CIntelligentPointer Trophy;             // +0xbc
    void FinishAction();
};

void CCreatureAction_UnsheatheToShowToSheatheTrophy::FinishAction()
{
    CCreatureAction_UnsheatheItemFromInventory::FinishAction();
    CThing* creature = ((CThing*)PCreature.GetPItem());
    ((CThingCreatureBase*)(((CThing*)PCreature.GetPItem())))->SetCurrentAction(CCreatureAction_ShowToSheatheTrophy(creature, ((CThing*)Trophy.GetPItem()), ShowAnimName));
}