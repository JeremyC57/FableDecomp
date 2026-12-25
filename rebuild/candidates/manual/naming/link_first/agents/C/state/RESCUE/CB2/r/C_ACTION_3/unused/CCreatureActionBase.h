#ifndef FABLE_ENGINE_CCREATUREACTIONBASE_H
#define FABLE_ENGINE_CCREATUREACTIONBASE_H
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE
// Retail opt-in (Codex pass 11 consolidation 2): the retail CCreatureActionBase model (row 0x00667450 CThingCreatureBase::ReactToGenericStrike); see below.
#include "engine/CBaseObject.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/EActionRegisteredType.h"
class CThing;class CThingCreatureBase;class CTCWeaponTrail;
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_PRECEEDING
class CAnimationEntry;
#endif
#include "stlport/fable_map.h"
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#include "engine/CIntelligentPointer.h"
#include "engine/CSoundPair.h"
class CAnimationEntry;
#endif
namespace NCreatureAction { class CActionEventBase; }
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
class CGameDefinitionManager;class CWorld;
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_GETTHINGMANAGER
class CThingManager;
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_PEEKWORLD
class CWorld;
#endif
// Original Ego_r TPI0x221c9; native factories and calls prove vtable slots40-42.
// Complete native sizea8 after the three retail container reductions.
#ifdef FABLE_RETAIL_VT_CCREATUREACTIONBASE
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
#endif
class CCreatureActionBase : public CBaseObject {
#ifdef FABLE_RETAIL_VT_CCREATUREACTIONBASE
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
protected:
    CCreatureActionBase(long, long);
public:
    CCreatureActionBase(CThingCreatureBase &, const CSoundPair &, long, long);
    CCreatureActionBase(CThingCreatureBase &, float, float, const CAnimationEntry &, const CSoundPair &, long, long);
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
#endif
#ifdef FABLE_RETAIL_EXPRESSION_FRAME
public:bool HasPerformedAction()const;
#endif
public:
#ifdef FABLE_RETAIL_READ_ACTION
protected:
    const class CPlayer& PeekPlayer() const;
public:
#endif
    static CCountedPointer<CCreatureActionBase> __fastcall GetPActionFromEnum(EActionRegisteredType,CThingCreatureBase&);
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_SETCREATURE
protected:
    // Opt-in (NF52, rows 0x00692E50 / 0x00857430): Ego_r.pdb ?SetCreature@CCreatureActionBase@@IAEXAAVCThingCreatureBase@@@Z (protected,
    // Ego_r 0x00519220), out of line in retail at 0x006928C0. Declaration only, no layout change.
    void SetCreature(CThingCreatureBase& creature);                    // 0x006928C0
public:
#endif
    // RegisterActionEventTypes 0x006932B0 (Ego_r 0x00519CE0 / FableWin 0x01DB27E0 ?RegisterActionEventTypes@CCreatureActionBase@@SIXXZ).
    static void __fastcall RegisterActionEventTypes();
private:
    // Static members (both PDBs: `dynamic initializer for 'CCreatureActionBase::RegisteredActionEvents'`); retail 0x013BA8BC
    // ?RegisteredActionEvents@CCreatureActionBase@@0V?$map@VCCharString@@V?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@...
    // (private static, keyed by GetHook()); DebugEventTrace is the bool 0x006932B0 clears last.
    static std::map<CCharString,CCountedPointer<NCreatureAction::CActionEventBase> > RegisteredActionEvents;
    static bool DebugEventTrace;
public:
public:
#ifdef FABLE_TEST_CREATURE_ACTION_LIFETIME
    CCreatureActionBase();
    friend struct CreatureActionLifetimeFixture;
#endif
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual ~CCreatureActionBase();
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
    // NF270 opt-in (row 0x006A0D50 CCreatureAction_UseObject copy constructor): Ego_r.pdb 0x0042B6B0 + FableWin.pdb 0x018C2740
    // ??0CCreatureActionBase@@QAE@ABV0@@Z (public), out of line in retail at 0x0062EBC0 (landed row). Declaration only.
    CCreatureActionBase(const CCreatureActionBase& other);              // 0x0062EBC0
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR
    // Opt-in (agent BEH4, 2026-12-06, run ctorref: row 0x008546C0 CCreatureAction_SpiritAttack's by-reference constructor): Ego_r.pdb 0x0051B2E0 +
    // FableWin.pdb 0x01DB5A50 ??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@ABVCSoundPair@@JJ@Z (public; retail 0x00693C70, out of line,
    // the landed row's Leaf). Declaration only, no layout change.
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    CCreatureActionBase(CThingCreatureBase& creature, const class CSoundPair& sound, long interruptionGroup, long interruptionPriority);   // 0x00693C70
#endif
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
    // Opt-in (wf11, row 0x009810B0): Ego_r.pdb ??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z
    // (retail 0x00693B30, out of line) and the protected static __fastcall
    // ?GetRandomAnimFromName@CCreatureActionBase@@KIABVCAnimationEntry@@ABVCThingCreatureBase@@ABVCCharString@@@Z (0x006924B0, landed);
    // both used by the same-TU CCreatureAction_SendMessage constructor 0x00982210. Declarations only. (Also chunk 2026, row 0x0092DA20:
    // the inline CCreatureAction_GetInBed constructor, out-of-line COMDAT 0x0092E300, calls the base constructor 0x00693B30.)
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    CCreatureActionBase(CThingCreatureBase& creature, float speed, float blendTime, const class CAnimationEntry& animation,
        const class CSoundPair& sound, long a, long b);                 // 0x00693B30
#endif
protected:
    static const class CAnimationEntry& __fastcall GetRandomAnimFromName(const CThingCreatureBase& creature, const CCharString& name);   // 0x006924B0
public:
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void EditUpdate(float);
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void PerformAction() =0;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void FinishAction();
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsPlayingAnimation() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual long GetAnimDelayTime() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual long GetAnimationIndex() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual long GetAnimationTransitionInTime() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual long GetAnimationTransitionOutTime() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual unsigned long GetAnimExtraFlags() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual CCreatureActionBase * Clone() const =0;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void Initialise();
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsStrikeEvent(long) const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsStrikeEventActive() const;
#endif
public:
#ifdef FABLE_RETAIL_ACTION_EVENT_PARTICLE_PASS32
    void AddDependentThing(CThing& thing);
#endif
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsStrikeAction() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsPartOfComboChain() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsStrikeEventFinishedBeingActive() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsVitalStrike() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsKnockdownStrike() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsBlockCounter() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsMeleeFlourish() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsActionWithStrikeEventHelperName() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual CCharString GetStrikeEventHelperName() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsOverrideableByActionOfSamePriority() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void OnFrameUpdate(float);
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsQueuable() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsActionReadyForInterruption() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsActionReadyForInterruptionByMovement(const C3DVector &) const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsBlockable() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsAffectedByHaste() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsAffectedByHeroStats() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsPhysicsPushableByHero() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsAlwaysPhysicsPushableBySelfAvoidance() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsAlwaysUseAnimationMovement() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsClearingMovementVector() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsToHaveEmptyHands() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsToReplaceItemIfRemoved() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsPreventingQuickAccessItemUsage() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void SetHitter(const CThing &);
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void SetHitDirection(C3DVector);
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void SetHitPosition(C3DVector);
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual CTCWeaponTrail * GetWeaponTrailUsedInStrikeAction(long &) const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual float GetTotalTimeSeconds() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsToEvadeAllHits() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsToCauseRecoil() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsAbleToBeAttacked() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsPlayHitResponse() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsPreventingNormalMovement() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsPreventingLookTurning() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void OnBlowBlocked(bool);
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void OnFollowUpActionFailedToAdd();
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void UpdateActionRunningTime();
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsDecapitatingAttack() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool PreventSneaking() const;
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void FrameUpdate();
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsUsingAnimationMovement() const;
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsUsingForcedMovement() const;
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool IsMovementUsingPhysics() const;
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void UpdateActionMoveToPos();
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void InitialiseActionMovement();
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual float GetFrameUpdateTime() const;
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual float GetActionSpeedParameter() const;
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual float GetActionStartRunningTimeSeconds() const;
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool OverrideFaceWithDefault() const;
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool AllowsCombinationAnims() const;
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool CanAnimationTransitionOut() const;
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual void OnAnimationLoaded();
#endif
protected:
#ifndef FABLE_RETAIL_VT_CCREATUREACTIONBASE
    virtual bool WaitForMeshToLoad() const;
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_UPDATE
    // NF175 opt-in (q11935, row 0x006929A0): Ego_r.pdb 0x00519310 + FableWin.pdb 0x01DB6560 ?Update@CCreatureActionBase@@QAEXXZ (public; Ego_r
    // places it directly after PeekThingSearchTools 0x00519300, as retail 0x006929A0 follows 0x00692990). Declaration only; the access
    // returns to protected after it.
public:
    void Update();                                                       // 0x006929A0
protected:
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_UPDATEANIM
    // Opt-in (w22 agent2007, row 0x00665860 CThingCreatureBase::UpdateAnimation): Ego_r.pdb / FableWin.pdb
    // ?UpdateActionAnimation@CCreatureActionBase@@QAEXXZ (public, out of line in retail at 0x00694890). Declaration only.
public:
#ifdef FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
private:
    void InitialiseActionPause();
    void InitialiseActionTime();
    void InitialiseActionEvents();
public:
#endif
    void UpdateActionAnimation();                                        // 0x00694890
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
    // Chunk 764 (row 0x00859660 CCombatActionBase::ResetMeleeCombatAbilityEffects): Ego_r.pdb protected accessors, out of line in
    // retail: ?PeekDefinitionManager@CCreatureActionBase@@IBEABVCGameDefinitionManager@@XZ 0x00692910 and
    // ?GetWorld@CCreatureActionBase@@IAEAAVCWorld@@XZ 0x00692940.
protected:
    const CGameDefinitionManager& PeekDefinitionManager() const;       // 0x00692910
    CWorld& GetWorld();                                                  // 0x00692940
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_PEEKWORLD
    // Retail opt-in (wf9, row 0x00867B40 CCombatAction_GenericStrikeResponseKnockdown::FinishAction): Ego_r.pdb protected const accessor
    // ?PeekWorld@CCreatureActionBase@@IBEABVCWorld@@XZ (Ego_r 0x005192B0, right after GetWorld 0x005192A0), out of line in retail at
    // 0x00692950 (`add ecx,8 ; call GetPItem ; mov ecx,eax ; jmp CThing::PeekWorld 0x004C7AB0`). Declaration only.
protected:
    const CWorld& PeekWorld() const;                                     // 0x00692950
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_GETPLAYER
    // NF155 opt-in (q4745, row 0x00692930): Ego_r.pdb 0x00519290 + FableWin.pdb 0x01DB6430 ?GetPlayer@CCreatureActionBase@@IAEAAVCPlayer@@XZ
    // (protected; Ego_r lists it right before GetWorld 0x005192A0, as retail 0x00692930 before GetWorld 0x00692940), out of line in retail
    // (`add ecx,8 ; call GetPItem ; mov ecx,eax ; jmp CThing::GetPlayer 0x004C7A30`). Declaration only.
protected:
    CPlayer& GetPlayer();                                                // 0x00692930
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_PEEKTHINGSEARCHTOOLS
    // NF155 opt-in (q5083, row 0x00692990): Ego_r.pdb 0x00519300 + FableWin.pdb 0x01DB6530
    // ?PeekThingSearchTools@CCreatureActionBase@@IBEABVCThingSearchTools@@XZ (protected const; right after GetThingManager in both PDBs, as
    // retail 0x00692990 after 0x00692980), out of line in retail (`add ecx,8 ; call GetPItem ; mov ecx,eax ; jmp
    // CThing::PeekThingSearchTools 0x004C7A60`). Declaration only.
protected:
#ifdef FABLE_RETAIL_DAMAGE_ACTION_PASS29
    class CWorldMap& GetWorldMap();
#endif
    const CThingSearchTools& PeekThingSearchTools() const;              // 0x00692990
#endif
#if defined(FABLE_RETAIL_CCREATUREACTIONBASE_HASPERFORMEDACTION) && !defined(FABLE_RETAIL_EXPRESSION_FRAME)
    // Retail opt-in (chunk Q17, row 0x008BF500): Ego_r.pdb ?HasPerformedAction@CCreatureActionBase@@QBE_NXZ (public const), out of line in
    // retail at 0x006925A0 (`mov al,[ecx+62h] ; ret`). Declaration only (the EXPRESSION_FRAME opt-in declares the same member).
public:
    bool HasPerformedAction() const;                                     // 0x006925A0
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_GETFRAMESRUNNING
public:
    // Nested opt-in (chunk Q25, row 0x00847520): Ego_r.pdb / FableWin.pdb ?GetFramesRunning@CCreatureActionBase@@QBEJXZ, out of line
    // in retail at 0x006925C0 (`mov eax,[ecx+1Ch] ; ret`: FramesRunning). Declaration only.
    long GetFramesRunning() const;                                       // 0x006925C0
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_GETACTIONID
    // Retail opt-in (chunk Q17, rows 0x00966030 / 0x00965640 OnReplace): Ego_r.pdb / FableWin.pdb ?GetActionID@CCreatureActionBase@@QBEJXZ
    // (public), out of line in retail at 0x00692620. Declaration only.
public:
    long GetActionID() const;                                            // 0x00692620
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_GETTHINGMANAGER
    // agentNF16 (row 0x00692980): Ego_r.pdb / FableWin.pdb protected accessor ?GetThingManager@CCreatureActionBase@@IAEAAVCThingManager@@XZ,
    // out of line in retail at 0x00692980 (`add ecx,8 ; call GetPItem 0x00A01B50 ; mov eax,[0x013B8A1C] ; ret`).
protected:
    CThingManager& GetThingManager();                                    // 0x00692980
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_SETANIMATION
    // Retail opt-in (wf7, row 0x00847DF0 CCreatureAction_UseLamp::Initialise): Ego_r.pdb ?SetAnimation@CCreatureActionBase@@IAEXABVCAnimationEntry@@MM@Z
    // (protected), out of line in retail at 0x00693030 (landed). Declaration only.
protected:
    void SetAnimation(const class CAnimationEntry& anim, float a, float b);   // 0x00693030
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_GETTOTALTIMEWORLDFRAMES
    // Retail opt-in (wf7, row 0x00847DF0): Ego_r.pdb ?GetTotalTimeWorldFrames@CCreatureActionBase@@QBEJXZ (public const), out of line in
    // retail at 0x006925B0 (`mov eax,[ecx+10h] ; ret`: TotalTime). Declaration only.
public:
    long GetTotalTimeWorldFrames() const;                                // 0x006925B0
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_SETPITEMREMOVED
    // agentNF19 (row 0x0072D360): Ego_r.pdb 0x00525E80 / FableWin.pdb 0x01DD0230
    // ?SetPItemRemoved@CCreatureActionBase@@QAEXV?$CIntelligentPointer@VCThing@@@@@Z (public; stores the by-value pointer into
    // PItemRemoved +0x2C). Needs FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS (CIntelligentPointer). Declaration only.
public:
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_SETPITEMREMOVED_BODY
    // NF98 per-TU opt-in (round 8, row 0x0072C790 CTCSpecialAbilities::SetupEnflameSpell): the same member with its body visible, as
    // retail expands it there (0x0072C887..0x0072C8B8: the by-value pointer built in place, GetPItem on it, SetPItem into PItemRemoved
    // +0x2C, the temporary destroyed) while the same TU calls the out-of-line copy 0x0072D360 from SetupBerserk (0x0072CC81). The one
    // definition: row 0x0072D360 includes this body too and emits it as a pick-any COMDAT (nf88 scaffolding), so no TU defines it strongly.
    void SetPItemRemoved(CIntelligentPointer<CThing> item) { PItemRemoved.SetPItem(item.GetPItem()); }
#else
    void SetPItemRemoved(CIntelligentPointer<CThing> item);           // 0x0072D360
#endif
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_REINITIALISEACTIONID
    // Opt-in (agent BEH44, 2026-12-07, run uSB, rows 0x00692450 / 0x008B0780): declarations only, no layout change. Ego_r.pdb (0x00518DA0) +
    // FableWin.pdb (0x01DB53C0) ?ReinitialiseActionID@CCreatureActionBase@@QAEXXZ (public, out of line at 0x00692450) and the private static
    // counter it advances, ?StaticCurrentActionID@CCreatureActionBase@@0JA (Ego_d carved PUB32 only: one PDB; retail 0x013BA8B4).
public:
    void ReinitialiseActionID();                                         // 0x00692450
private:
    static long StaticCurrentActionID;                                   // 0x013BA8B4
#endif
protected:
 CIntelligentPointer<CThingCreatureBase> PCreature;
#ifdef FABLE_RETAIL_DRAGON_SWOOP_PASS29
public:
    // Ego_r 00518F30 and FableWin 01DB9290, called by DragonSwoop::FrameUpdate.
    float GetPercentageComplete() const;
protected:
#endif
 long TotalTime;
 long ActionTime;
 long AnimDelayTime;
 long FramesRunning;
 long InterruptionGroupID;
 long InterruptionPriority;
 long ActionID;
 CIntelligentPointer<CThing> PItemRemoved;
 CSoundPair Sounds;
 unsigned long PlayingSoundID;
 float RunningTimeSeconds;
 float LastRunningTimeSeconds;
 long StartFrame;
 long PauseFrame;
 long PauseTimer;
 C3DVector AnimMovementStep;
 bool AddedActionAnim;
 bool Finished;
 bool PerformedAction;
 bool Initialised;
 long NextMovementPosWorldFrame;
 C3DVector NextMovementPos;
#ifdef FABLE_RETAIL_COMBAT_NEXT_POS_PASS27
public:
    const CCountedPointer<CAnimationEntry>& GetPAnimationEntry() const { return PAnimEntry; }
protected:
#endif
 CCountedPointer<CAnimationEntry> PAnimEntry;
 CCountedPointer<CAnimationEntry> PPreceedingPAnimEntry;
private:
 std::vector<CCountedPointer<NCreatureAction::CActionEventBase>,std::allocator<CCountedPointer<NCreatureAction::CActionEventBase> > > ActionEvents;
 std::map<long,CCharString,std::less<long>,std::allocator<std::pair<long const ,CCharString> > > CutSceneEvents;
 std::vector<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing> > > DependentThings;
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_GETDEPENDENTTHINGS
 // Retail opt-in (chunk Q17, row 0x008BF500 CCreatureAction_GenericFireProjectileWeapon::FinishAction): FableWin.pdb
 // ?GetDependentThings@CCreatureActionBase@@IAEAAV?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@XZ
 // (protected, 0x02A023E0; no Ego_r.pdb or Fable.exe copy: inline, the row reads DependentThings +0x9C / +0xA0 in place).
protected:
 std::vector<CIntelligentPointer<CThing> >& GetDependentThings() { return DependentThings; }
#endif
#elif defined(FABLE_RETAIL_CCREATUREACTIONBASE_PRECEEDING)
public:
    // Ego_r221ae public non-const reference accessor; FableWin0281d460.
    CCountedPointer<CAnimationEntry>& GetPPreceedingAnimationEntry(){return PPreceedingPAnimEntry;}
protected:
    unsigned char _pad_0x08[0x74];
    CCountedPointer<CAnimationEntry> PPreceedingPAnimEntry;
    unsigned char _pad_0x84[0x24];
#elif defined(FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE)
    // chunk 751 (row 0x00854720 CCreatureAction_SpiritReturnToHero::PerformAction): Ego_r.pdb PCreature
    // (CIntelligentPointer<CThingCreatureBase>) at +0x08; the rest stays opaque. Needs engine/CIntelligentPointer.h first.
protected: CIntelligentPointer<CThingCreatureBase> PCreature; unsigned char _pad_0x10[0x98];
#elif defined(FABLE_RETAIL_CCREATUREACTIONBASE_INTERRUPTION)
    // Retail opt-in (chunk 796, row 0x008E9B70 NCreatureMode::CModeStrafe::AnimUpdate): Ego_r.pdb InterruptionGroupID +0x20,
    // InterruptionPriority +0x24 and Finished +0x61 (no STLport member before them, so the Ego_r offsets hold), read in retail as
    // `cmp [eax+20h],64h` / `cmp [eax+24h],96h` / `mov cl,[eax+61h]`; the accessors are Ego_r.pdb ?GetInterruptionGroupID@CCreatureActionBase@@QBEJXZ,
    // ?GetInterruptionPriority@CCreatureActionBase@@QBEJXZ and ?IsFinished@CCreatureActionBase@@QBE_NXZ (inline in retail). The rest stays opaque.
public:
    long GetInterruptionGroupID() const { return InterruptionGroupID; }
    long GetInterruptionPriority() const { return InterruptionPriority; }
    bool IsFinished() const { return Finished; }
protected:
    unsigned char _pad_0x08[0x18];
    long InterruptionGroupID;                                            // +0x20
    long InterruptionPriority;                                           // +0x24
    unsigned char _pad_0x28[0x39];
    bool Finished;                                                       // +0x61
    unsigned char _pad_0x62[0x46];
#else
protected: unsigned char _pad_0x08[0xa0];
#endif
#if defined(FABLE_RETAIL_CCREATUREACTIONBASE_SETCURRENTACTION) && defined(FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS)
    // Opt-in (agent BEH35, 2026-12-07, rows 0x006644F0 CThingCreatureBase::SetCurrentAction / 0x00669280): the members SetCurrentAction uses.
    // Ego_r.pdb 0x005198C0 + FableWin.pdb 0x01DB4E50 ?HasPrecedingAction@CCreatureActionBase@@QBE_NXZ (out of line, retail 0x00692EC0);
    // Ego_r.pdb 0x00519940 + FableWin.pdb 0x01DB4ED0 ?GetPrecedingAction@CCreatureActionBase@@QBEXAAPAV1@@Z (out of line, retail 0x00692F30);
    // Ego_r.pdb 0x00545550 + FableWin.pdb 0x01D941B0 ?SetPPreceedingAnimationEntry@CCreatureActionBase@@QAEXAAV?$CCountedPointer@VCAnimationEntry@@@@@Z
    // (out of line, retail 0x00669280: Ego_r order SetKiller 0x00545500 / this / CEventDied ctor 0x005455B0 = retail 0x00669230 / 0x00669280 /
    // 0x00669300); FableWin.pdb only (one PDB set, inline): ?GetPAnimationEntry@CCreatureActionBase@@QAEAAV?$CCountedPointer@VCAnimationEntry@@@@XZ
    // and ?IsFinished@CCreatureActionBase@@QBE_NXZ. No layout change.
public:
    bool HasPrecedingAction() const;                                     // 0x00692EC0
    void GetPrecedingAction(CCreatureActionBase*& action) const;         // 0x00692F30
    void SetPPreceedingAnimationEntry(CCountedPointer<CAnimationEntry>& entry);   // 0x00669280
    CCountedPointer<CAnimationEntry>& GetPAnimationEntry() { return PAnimEntry; }
    bool IsFinished() const { return Finished; }
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_REGISTEREDACTIONS
    // Retail opt-in (wfE11, row 0x006F5C10 CCreatureActionBase::StatRegisterClass): the static action-prototype map (Ego_r.pdb / FableWin.pdb
    // `dynamic initializer for 'CCreatureActionBase::RegisteredActions'`; retail 0x013BA8C8, insert_unique 0x006F5400; private like
    // RegisteredActionEvents) and ?StatRegisterClass@CCreatureActionBase@@SIXXZ (Ego_r / FableWin), which fills it. No layout change.
    static std::map<EActionRegisteredType,CCountedPointer<CCreatureActionBase> > RegisteredActions;
public:
    static void __fastcall StatRegisterClass();                         // 0x006F5C10
#endif
};
FABLE_STATIC_ASSERT_AT(338, sizeof(CCreatureActionBase)==0xa8);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CCreatureActionBase = 0xb4.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CCreatureActionBase = 0xa8.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CAnimationEntry;
class CCPPointerInfo;

#pragma pack(push, 1)
#ifdef FABLE_RETAIL_VT_CCREATUREACTIONBASE
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
#endif
class CCreatureActionBase {
#ifdef FABLE_RETAIL_VT_CCREATUREACTIONBASE
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
protected:
    CCreatureActionBase(long, long);
public:
    CCreatureActionBase(CThingCreatureBase &, const CSoundPair &, long, long);
    CCreatureActionBase(CThingCreatureBase &, float, float, const CAnimationEntry &, const CSoundPair &, long, long);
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
#endif
public:
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_STATREGISTER
    // Opt-in (chunk 2051, row 0x004A6E30 CWorld::Init): Ego_r.pdb / FableWin.pdb ?StatRegisterClass@CCreatureActionBase@@SIXXZ, retail 0x006F5C10 (registers every
    // action prototype in the Registry map 0x013BA8C8 through insert_unique 0x006F5400 after RegisterActionEventTypes 0x006932B0;
    // the catalog's global "StatRegisterClass" label lacks the class). Declaration only: no layout change.
    static void __fastcall StatRegisterClass();                      // 0x006F5C10
#endif
#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_INITIALISEACTIONTIME
    // NF378 add-only opt-in (row 0x00692400): Ego_r.pdb / FableWin.pdb ?InitialiseActionTime@CCreatureActionBase@@AAEXXZ (private, out of
    // line). Declaration only: no layout change.
private:
    void InitialiseActionTime();                                     // 0x00692400
public:
#endif
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    PCreature[0x8];                         // +0x08 CIntelligentPointer<CThingCreatureBase>
    long             TotalTime;                              // +0x10
    long             ActionTime;                             // +0x14
    long             AnimDelayTime;                          // +0x18
    long             FramesRunning;                          // +0x1c
    long             InterruptionGroupID;                    // +0x20
    long             InterruptionPriority;                   // +0x24
    long             ActionID;                               // +0x28
    unsigned char    PItemRemoved[0x8];                      // +0x2c CIntelligentPointer<CThing>
    long             Sounds_FirstSound;                      // +0x34 CSoundPair::FirstSound
    long             Sounds_LastSound;                       // +0x38 CSoundPair::LastSound
    unsigned long    PlayingSoundID;                         // +0x3c
    float            RunningTimeSeconds;                     // +0x40
    float            LastRunningTimeSeconds;                 // +0x44
    long             StartFrame;                             // +0x48
    long             PauseFrame;                             // +0x4c
    long             PauseTimer;                             // +0x50
    float            AnimMovementStep_X;                     // +0x54 C3DVector::X
    float            AnimMovementStep_Y;                     // +0x58 C3DVector::Y
    float            AnimMovementStep_Z;                     // +0x5c C3DVector::Z
    bool             AddedActionAnim;                        // +0x60
    bool             Finished;                               // +0x61
    bool             PerformedAction;                        // +0x62
    bool             Initialised;                            // +0x63
    long             NextMovementPosWorldFrame;              // +0x64
    float            NextMovementPos_X;                      // +0x68 C3DVector::X
    float            NextMovementPos_Y;                      // +0x6c C3DVector::Y
    float            NextMovementPos_Z;                      // +0x70 C3DVector::Z
    CAnimationEntry* PAnimEntry_Data;                        // +0x74 CCountedPointer<CAnimationEntry>::Data
    CCPPointerInfo*  PAnimEntry_Info;                        // +0x78 CCountedPointer<CAnimationEntry>::Info
    CAnimationEntry* PPreceedingPAnimEntry_Data;             // +0x7c CCountedPointer<CAnimationEntry>::Data
    CCPPointerInfo*  PPreceedingPAnimEntry_Info;             // +0x80 CCountedPointer<CAnimationEntry>::Info
    unsigned char    ActionEvents[0xc];                      // +0x84 vector<CCountedPointer<NCreatureAction::CActionEventBase>,std::allocator<CCountedPointer<NCreatureAction::CActionEventBase>_>_>
    unsigned char    CutSceneEvents[0xc];                    // +0x90 map<long,CCharString,std::less<long>,std::allocator<std::pair<long_const_,CCharString>_>_>
    unsigned char    DependentThings[0xc];                   // +0x9c vector<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(401, sizeof(CCreatureActionBase) == 0xa8);
FABLE_STATIC_ASSERT_AT(402, offsetof(CCreatureActionBase, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(403, offsetof(CCreatureActionBase, PCreature) == 0x8);
FABLE_STATIC_ASSERT_AT(404, offsetof(CCreatureActionBase, TotalTime) == 0x10);
FABLE_STATIC_ASSERT_AT(405, offsetof(CCreatureActionBase, ActionTime) == 0x14);
FABLE_STATIC_ASSERT_AT(406, offsetof(CCreatureActionBase, AnimDelayTime) == 0x18);
FABLE_STATIC_ASSERT_AT(407, offsetof(CCreatureActionBase, FramesRunning) == 0x1c);
FABLE_STATIC_ASSERT_AT(408, offsetof(CCreatureActionBase, InterruptionGroupID) == 0x20);
FABLE_STATIC_ASSERT_AT(409, offsetof(CCreatureActionBase, InterruptionPriority) == 0x24);
FABLE_STATIC_ASSERT_AT(410, offsetof(CCreatureActionBase, ActionID) == 0x28);
FABLE_STATIC_ASSERT_AT(411, offsetof(CCreatureActionBase, PItemRemoved) == 0x2c);
FABLE_STATIC_ASSERT_AT(412, offsetof(CCreatureActionBase, Sounds_FirstSound) == 0x34);
FABLE_STATIC_ASSERT_AT(413, offsetof(CCreatureActionBase, Sounds_LastSound) == 0x38);
FABLE_STATIC_ASSERT_AT(414, offsetof(CCreatureActionBase, PlayingSoundID) == 0x3c);
FABLE_STATIC_ASSERT_AT(415, offsetof(CCreatureActionBase, RunningTimeSeconds) == 0x40);
FABLE_STATIC_ASSERT_AT(416, offsetof(CCreatureActionBase, LastRunningTimeSeconds) == 0x44);
FABLE_STATIC_ASSERT_AT(417, offsetof(CCreatureActionBase, StartFrame) == 0x48);
FABLE_STATIC_ASSERT_AT(418, offsetof(CCreatureActionBase, PauseFrame) == 0x4c);
FABLE_STATIC_ASSERT_AT(419, offsetof(CCreatureActionBase, PauseTimer) == 0x50);
FABLE_STATIC_ASSERT_AT(420, offsetof(CCreatureActionBase, AnimMovementStep_X) == 0x54);
FABLE_STATIC_ASSERT_AT(421, offsetof(CCreatureActionBase, AnimMovementStep_Y) == 0x58);
FABLE_STATIC_ASSERT_AT(422, offsetof(CCreatureActionBase, AnimMovementStep_Z) == 0x5c);
FABLE_STATIC_ASSERT_AT(423, offsetof(CCreatureActionBase, AddedActionAnim) == 0x60);
FABLE_STATIC_ASSERT_AT(424, offsetof(CCreatureActionBase, Finished) == 0x61);
FABLE_STATIC_ASSERT_AT(425, offsetof(CCreatureActionBase, PerformedAction) == 0x62);
FABLE_STATIC_ASSERT_AT(426, offsetof(CCreatureActionBase, Initialised) == 0x63);
FABLE_STATIC_ASSERT_AT(427, offsetof(CCreatureActionBase, NextMovementPosWorldFrame) == 0x64);
FABLE_STATIC_ASSERT_AT(428, offsetof(CCreatureActionBase, NextMovementPos_X) == 0x68);
FABLE_STATIC_ASSERT_AT(429, offsetof(CCreatureActionBase, NextMovementPos_Y) == 0x6c);
FABLE_STATIC_ASSERT_AT(430, offsetof(CCreatureActionBase, NextMovementPos_Z) == 0x70);
FABLE_STATIC_ASSERT_AT(431, offsetof(CCreatureActionBase, PAnimEntry_Data) == 0x74);
FABLE_STATIC_ASSERT_AT(432, offsetof(CCreatureActionBase, PAnimEntry_Info) == 0x78);
FABLE_STATIC_ASSERT_AT(433, offsetof(CCreatureActionBase, PPreceedingPAnimEntry_Data) == 0x7c);
FABLE_STATIC_ASSERT_AT(434, offsetof(CCreatureActionBase, PPreceedingPAnimEntry_Info) == 0x80);
FABLE_STATIC_ASSERT_AT(435, offsetof(CCreatureActionBase, ActionEvents) == 0x84);
FABLE_STATIC_ASSERT_AT(436, offsetof(CCreatureActionBase, CutSceneEvents) == 0x90);
FABLE_STATIC_ASSERT_AT(437, offsetof(CCreatureActionBase, DependentThings) == 0x9c);

#endif // FABLE_RETAIL_CCREATUREACTIONBASE
#endif // FABLE_ENGINE_CCREATUREACTIONBASE_H
