// CCreatureAction_StopEatingAtTable::CCreatureAction_StopEatingAtTable(CThingCreatureBase& creature) -- initialise the table transition animation and mode.
// Leaf: ??0CCreatureAction_StopEatingAtTable@@QAE@AAVCThingCreatureBase@@@Z
// Identity: proven; own RTTI 01296DCC and exact PDB one-creature-reference ctor; original base ctor00842A20(Creature&,constCCharString&,NCreatureMode::EMode); own animation literal ST_SAT_EATING_OUTOF; real enum argument 40.
// Signature audit: original CCharString(const char*,long) uses PDB ??0CCharString@@QAE@PBDJ@Z; old int/H alias removed, actual test constructor corrected too.
// Layout: generated action headers flatten CBaseClass/CBaseObject hierarchy and omit inherited constructor API; local original base chain preserves action168/tableMode+168. CThingCreatureBase only a reference tag, no object fields or size. CCharString header absent. Enum identifier labels are descriptive; original enum type and values are proven.
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
class CThingCreatureBase;class CCharStringData;class CCharString{public:CCharStringData* PStringData;CCharString(const char*,long=-1);~CCharString();};namespace NCreatureMode{enum EMode{MODE_TABLE_NONE=0,MODE_TABLE_DRINK=39,MODE_TABLE_EAT=40};}
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CBaseObjectPointer;class CBaseObject:public CBaseClass{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual ~CBaseObject();
public:
    virtual void Validate() const;
public:CBaseObjectPointer* IntelligentPointer;};class CCreatureActionBase:public CBaseObject{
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
public:unsigned char _unmodeled08[0xa8-8];};class CCreatureAction_PutDownThingAtTable:public CCreatureActionBase{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
public:NCreatureMode::EMode Mode;CCreatureAction_PutDownThingAtTable(CThingCreatureBase&,const CCharString&,NCreatureMode::EMode);};
class CCreatureAction_StopEatingAtTable:public CCreatureAction_PutDownThingAtTable{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
public:CCreatureAction_StopEatingAtTable(CThingCreatureBase&);};
CCreatureAction_StopEatingAtTable::CCreatureAction_StopEatingAtTable(CThingCreatureBase& creature):CCreatureAction_PutDownThingAtTable(creature,"ST_SAT_EATING_OUTOF",NCreatureMode::MODE_TABLE_EAT){}