// CCreatureAction_ProjectileCrouch::CCreatureAction_ProjectileCrouch(CThingCreatureBase& creature, CThingCreatureBase& target, bool turnToFaceTarget) -- crouch combat action (priority 0x96, SWORD_SWING sounds, CROUCH animation); when turning, remembers the target's position to face
// Leaf: ??0CCreatureAction_ProjectileCrouch@@QAE@AAVCThingCreatureBase@@0_N@Z
// Plan phase 5 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the local map's CArray member Data is the header's CArray base (Ego_r: CVectorMap derives CArray<pair<K,V> >): Data.end() / begin() / size() read through the base; the local same-TU LowerBound bodies removed (the header defines the same-TU noinline bodies).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B8260, 171 bytes, thiscall, `ret 0xc`.
// Identity (proven): stores vtable 0x0127AC94 (.?AVCCreatureAction_ProjectileCrouch@@); Ego_r.pdb 0x008F0FE0 / FableWin.pdb carry
//   ??0CCreatureAction_ProjectileCrouch@@QAE@AAVCThingCreatureBase@@0_N@Z (the bool one; the twin 0x008B8310 takes const C3DVector&).
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, CCharString::~CCharString() 0x0099EAE0,
//   CCombatActionBase::GetSoundPair(const CThingCreatureBase&, const CCharString&) 0x008561A0 (static __fastcall),
//   CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30,
//   CCombatActionBase::SetCombatAnimation(const CCharString&) 0x008574D0, CThing::GetPos() const 0x004C73D0.
// Strings: 0x0127AC80 "SWORD_SWING", 0x01267B28 "CROUCH" (read from the retail image).
// Layout: Ego_r TurnToFaceTarget +300 / FacePos +301 of 316 -> retail +0x114 / +0x115 (C3DVector has alignment 1).
// ---- Shared model (retail layouts; names from Ego_r.pdb / FableWin.pdb) ----
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_VT_CBASEOBJECT
#include "engine/CThing.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
#include "fable_compiler.h"
class CBaseObject;
class CBaseObjectPointer;
class CTCBase;
class CTCPhysicsBase;
#pragma pack(push, 1)   // C3DVector has alignment 1: Ego_r puts CCreatureAction_ProjectileCrouch::FacePos at +301, size 316
#include "engine/C3DVector.h"
#pragma pack(pop)


#include "engine/CArray.h"

#include "engine/CVectorMap.h"
// Same-TU bodies of the two retail LowerBound instances (STLport lower_bound over the sorted pairs), kept out of line:
// VC7.1 then knows the key's address does not escape and shares its frame word with the component out-pointer.
#pragma auto_inline(off)
#pragma auto_inline(on)

// Definition objects: CIVCountedPointeeBase (vptr, IVRefCount +0x04; slot 1 Delete) -> CResource (0x1C) -> CDefClassBase
// (PDefManager +0x1C). Virtual slots from FableWin.pdb in declaration order (the landed CCreatureAction_Drink::Initialise
// 0x00847AC0 calls slot 14 GetPSubDefInfo const).
class CCharString;
class CDefinitionManager;
class CDefString {
public:
    CDefString() : TablePos(0) { }
    CCharString GetString() const;                               // inline over g_DefStringTable (where used)
    long TablePos;                                               // +0x00
};
class CDefClassBase : public CResource {
public:
    class CSubDefInfo {
    public:
        long GlobalIndex;
    };
    virtual CDefString GetInstantiationName() const;             // 10
    virtual void SetInstantiationName(CDefString name);          // 11
    virtual void AddSubDef(const CCharString& name, long globalIndex, long flags);   // 12
    virtual void RemoveSubDef(const CCharString& name);          // 13
    // const / non-const overloads take their slots in reverse declaration order: const is slot 14 (+0x38).
    virtual CSubDefInfo* GetPSubDefInfo(const CCharString& name);                   // 15
    virtual const CSubDefInfo* GetPSubDefInfo(const CCharString& name) const;       // 14
    template <class T> bool GetSubDef(CDefPointer<const T>* out) const;
    CDefinitionManager* PDefManager;                             // +0x1C
};
class CThingBaseDef : public CDefClassBase { };
class CThingPhysical : public CThing { };
class CThingGameObject : public CThingPhysical { };
class CCreatureActionBase;
class CGameDefinitionManager;
class CWorldMap;
class CThingCreatureBase : public CThingGameObject {
public:
    bool SetCurrentAction(const CCreatureActionBase& action);    // 0x006644F0
    virtual bool IsPlayerCharacter() const = 0;                  // slot 77 (+0x134): CThingPlayerCreature 0x0052ABE0 true, CThingAICreature 0x00835940 false
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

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
                                      // retail sizeof 0xA8 (Ego_r 0xB4: three STL containers)
public:
    
    CIntelligentPointer<CThingCreatureBase> PCreature;           // +0x08
    long             TotalTime;                                  // +0x10
    long             ActionTime;                                 // +0x14
    long             AnimDelayTime;                              // +0x18
    long             FramesRunning;                              // +0x1C
    long             InterruptionGroupID;                        // +0x20
    long             InterruptionPriority;                       // +0x24
    long             ActionID;                                   // +0x28
    CIntelligentPointer<CThing> PItemRemoved;                    // +0x2C
    unsigned char    _pad34[0x60 - 0x34];
    bool             AddedActionAnim;                            // +0x60
    bool             Finished;                                   // +0x61
    bool             PerformedAction;                            // +0x62
    bool             Initialised;                                // +0x63
    unsigned char    _pad64[0xA8 - 0x64];
    bool HasPerformedAction() const;                             // 0x006925A0
    long GetTotalTimeWorldFrames() const;                        // 0x006925B0
    long GetFramesRunning() const;                               // 0x006925C0
    long GetFramesRemaining() const;                             // 0x006925D0
protected:
    const CGameDefinitionManager& PeekDefinitionManager() const; // 0x00692910
    CWorldMap& GetWorldMap();                                    // 0x00692C10 (folded with the const overload)
public:
};
// ---- end shared model ----
class CCharStringData;
class CSoundPair {
public:
    CSoundPair() : FirstSound(0), LastSound(0) { }
    long FirstSound;                                             // +0x00
    long LastSound;                                              // +0x04
};
class CMeleeCombatAbilityDef : public CDefClassBase { };
class CCombatActionBase : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CCombatActionBase();                                // 0x0062E900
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
           // retail sizeof 0x114 (Ego_r 0x12C)
public:
    CCombatActionBase(CThingCreatureBase& creature, CThing& target, long priority, const CSoundPair& sounds);   // 0x00857F30
    CCombatActionBase(CThingCreatureBase& creature, long priority, const CSoundPair& sounds);                  // 0x00858030
protected:
    static CSoundPair __fastcall GetSoundPair(const CThingCreatureBase& creature, const CCharString& name);    // 0x008561A0
public:
protected:
    void SetPMeleeAbility(CDefPointer<const CMeleeCombatAbilityDef> def) { PMeleeAbilityDef = def; }
public:
    void SetCombatAnimation(const CCharString& animName);        // 0x008574D0
    CIntelligentPointer<CThing>              PTarget;            // +0xA8
    CIntelligentPointer<const CThing>        PCameraPoint;       // +0xB0
    CDefPointer<const CMeleeCombatAbilityDef> PMeleeAbilityDef;  // +0xB8
    unsigned char _padBC[0x114 - 0xBC];
};
class CCreatureAction_ProjectileCrouch : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FrameUpdate();

public:
    CCreatureAction_ProjectileCrouch(CThingCreatureBase& creature, CThingCreatureBase& target, bool turnToFaceTarget);
    CCreatureAction_ProjectileCrouch(CThingCreatureBase& creature, CThingCreatureBase& target, const C3DVector& facePos);
    bool      TurnToFaceTarget;                                  // +0x114
    C3DVector FacePos;                                           // +0x115
};

CCreatureAction_ProjectileCrouch::CCreatureAction_ProjectileCrouch(CThingCreatureBase& creature, CThingCreatureBase& target, bool turnToFaceTarget)
    : CCombatActionBase(creature, target, 0x96, GetSoundPair(creature, "SWORD_SWING")), TurnToFaceTarget(turnToFaceTarget)
{
    SetCombatAnimation("CROUCH");
    if (turnToFaceTarget)
        FacePos = target.GetPos();
}