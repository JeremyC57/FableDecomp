// CAIStateGroup_TavernServer::PickUpJug() -- collect the jug from the bar: free the bar point and fail when the jug
// Leaf: ?PickUpJug@CAIStateGroup_TavernServer@@QAE_NXZ
// is dead; otherwise run a CCreatureAction_PickUpJug ("COLLECT_JUG_FROM_BAR", mode 0x29) to completion with the
// creature unpushable, then free the bar point, restore pushability and report whether the action succeeded.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00967930, length 232 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PJug +0x14, three times), FreeBarPoint @ 0x00967110
// (manifest files it under CAIStateGroup_TavernKeeper; it sits among the server bodies), CAIStateGroupBase::
// SetPushableByHero(bool) @ 0x0097E330, CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0,
// CCreatureAction_PickUpThingAtTable ctor @ 0x008440C0 (owner, thing, const CCharString&, mode), the derived vtable
// 0x012963A4 (CCreatureAction_PickUpJug, rtti-vtables.tsv), CAIStateGroupBase::AIAction_PerformActionAndWait
// @ 0x0097DB70 (action, false; 2 = done), the action's pointer member dtor @ 0x00A01C10 (+0xa8) and the action base
// dtor @ 0x00693EF0 (manifest "CPhysicsMeshInfo::~CPhysicsMeshInfo" is propagated).
// Shape: the creature a named local read before the jug fetch; the action is a block-scoped local (0xb4 bytes) built by an inline derived ctor whose animation name comes
// from an inline by-value helper (string built in the one-word slot before the pushes, destroyed before the vtable
// store); the `!= 2` bool (`setne bl`) is declared outside the block so it survives the action's destructors; the
// two tails each repeat FreeBarPoint + SetPushableByHero(true); IS_THING_ALIVE tests the dead bit through an inline
// CThing::IsDead(), which gives retail's colouring (&PJug/jug in edi, creature in ebx). Engine header is padding only,
// so a local model.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"
class CThingCreatureBase;

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CBaseObject.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;


inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p.Get()->IsDead())
            return true;
    }
    return false;
}

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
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
 public:                    // the action root (vptr + body up to the pointer member)
    unsigned char _body[0xa0];
};

class CCreatureAction_PickUpThingAtTable : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
 public:   // retail sizeof 0xb4
    CIntelligentPointer<CThing> PThing;             // +0xa8
    unsigned char _pad_0xb0[4];
    CCreatureAction_PickUpThingAtTable(CThingCreatureBase* owner, CThing* thing, const CCharString& animation, long mode);   // 0x008440C0
};

static inline CCharString PickUpJugAnimationName() { return CCharString("COLLECT_JUG_FROM_BAR", -1); }   // 0x012964BC

class CCreatureAction_PickUpJug : public CCreatureAction_PickUpThingAtTable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x012963A4
    CCreatureAction_PickUpJug(CThingCreatureBase* owner, CThing* jug)
        : CCreatureAction_PickUpThingAtTable(owner, jug, PickUpJugAnimationName(), 0x29) { }
};

enum EAIActionReturn { };
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
    protected: void SetPushableByHero(bool pushable);                   protected: // 0x0097E330 (NF313: IAE, both PDBs)
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool interruptible); public:   // 0x0097DB70
};

struct CAIStateGroup_TavernServer : CAIStateGroupBase {
    CIntelligentPointer<CThing> PJug;               // +0x14 CIntelligentPointer<CThingObject>
    void FreeBarPoint();                        // 0x00967110
    bool PickUpJug();
};

bool CAIStateGroup_TavernServer::PickUpJug()
{
    if (!IS_THING_ALIVE(PJug)) {
        FreeBarPoint();
        return false;
    }
    SetPushableByHero(false);
    bool failed;
    {
        CThingCreatureBase* creature = (CThingCreatureBase*)PBrain->PCreature;
        CCreatureAction_PickUpJug action(creature, PJug.Get());
        failed = AIAction_PerformActionAndWait(action, false) != 2;
    }
    if (failed) {
        FreeBarPoint();
        SetPushableByHero(true);
        return false;
    }
    FreeBarPoint();
    SetPushableByHero(true);
    return true;
}