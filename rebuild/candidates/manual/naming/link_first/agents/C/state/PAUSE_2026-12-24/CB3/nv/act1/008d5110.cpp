// CCreatureAction_FireMissileWeapon::CCreatureAction_FireMissileWeapon(CThingCreatureBase&, const CThing*) -- short constructor: base action on the "PROJECTILE_WEAPON_FIRE" animation, target pointer, accuracy from the creature, damage and build-up 1.0, no decapitation, no special shot
// Leaf: ??0CCreatureAction_FireMissileWeapon@@QAE@AAVCThingCreatureBase@@PBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D5110, 192 bytes, thiscall, `ret 8`. Vtable 0x01285424.
// Identity (proven): stores vtable 0x01285424 (RTTI .?AVCCreatureAction_FireMissileWeapon@@); `ret 8` = two arguments =
//   Ego_r.pdb ??0CCreatureAction_FireMissileWeapon@@QAE@AAVCThingCreatureBase@@PBVCThing@@@Z (donor 0x0090BE10, right after
//   the nine-argument ctor 0x0090BD10 = retail 0x008D5020); literal 0x0127F254 "PROJECTILE_WEAPON_FIRE".
// Callees: as 0x008D5020, plus CBaseIntelligentPointer::GetPItem 0x00A01B50 (on PCreature +8) and
//   CThingCreatureBase::GetShotAccuracyPercentage() const 0x00663B10 (returns long; `fild`).
// Shape: DelayTimer / PSpecialShotDef in the initialiser list (stored before the calls); the accuracy, the two 1.0f
//   factors and Decapitate are assigned in the body.
// Layout: Ego_r.pdb members at PDB offset - 0x0C (retail CCreatureActionBase 0xA8, PDB 0xB4), as the landed copy ctor.
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
class CBaseObject;
class CThing;
class CAnimationEntry;

class CCharString {
public:
    CCharString(const char* text, long length = -1);         // 0x0099EBF0
    ~CCharString();                                          // 0x0099EAE0
    void* PStringData;
};

class CSoundPair {
public:
    CSoundPair() : FirstSound(0), LastSound(0) { }
    long FirstSound;
    long LastSound;
};

class CThingCreatureBase {
public:
    virtual ~CThingCreatureBase();
    long GetShotAccuracyPercentage() const;                  // 0x00663B10
};

class CBaseIntelligentPointer {
public:
    virtual ~CBaseIntelligentPointer();
    CBaseIntelligentPointer();                               // 0x00A01B10
    CBaseObject* GetPItem() const;                           // 0x00A01B50
    void SetPItem(CBaseObject* item);                        // 0x00A01B90
    void* PData;                                             // +4
};

template <class T>
class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    virtual ~CIntelligentPointer();
    T* operator->() const { return (T*)GetPItem(); }
};

class CDefPointeeBase {                                      // counted def: vptr, reference count at +4
public:
    virtual ~CDefPointeeBase();
    virtual void Delete() const;                             // slot 1
    mutable long RefCount;                                   // +4 (descriptive)
};

class CMeleeCombatAbilityDef : public CDefPointeeBase { };

template <class T>
class CDefPointer {
public:
    CDefPointeeBase* Object;
    CDefPointer() : Object(0) { }
    CDefPointer(const CDefPointer& other) : Object(other.Object) { if (Object) ++Object->RefCount; }
    ~CDefPointer() { if (Object && --Object->RefCount == 0) Object->Delete(); }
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

public:
    CCreatureActionBase(CThingCreatureBase& creature, float a, float b, const CAnimationEntry& anim, const CSoundPair& sound,
                        long c, long d);                     // 0x00693B30
    
    CIntelligentPointer<CThingCreatureBase> PCreature;       // +0x08
    unsigned char _body[0xa8 - 0x10];                        // retail sizeof(CCreatureActionBase) 0xA8
protected:
    static const CAnimationEntry& __fastcall GetRandomAnimFromName(const CThingCreatureBase& creature,
                                                                const CCharString& name);   // 0x006924B0
};

class CCreatureAction_FireMissileWeapon : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual void FrameUpdate();
    virtual long GetAnimationTransitionOutTime() const;
    virtual CCreatureActionBase *Clone() const;

public:
    CIntelligentPointer<const CThing> PTarget;               // +0xA8
    float ShotAccuracyPercentage;                            // +0xB0
    float ShotDamageMultiplier;                              // +0xB4
    float ShotBuildupTime;                                   // +0xB8
    bool Decapitate;                                         // +0xBC
    long DelayTimer;                                         // +0xC0
    CDefPointer<const CMeleeCombatAbilityDef> PSpecialShotDef;   // +0xC4
    CCreatureAction_FireMissileWeapon(CThingCreatureBase& creature, const CThing* target);
    virtual ~CCreatureAction_FireMissileWeapon();
};

CCreatureAction_FireMissileWeapon::CCreatureAction_FireMissileWeapon(CThingCreatureBase& creature, const CThing* target)
    : CCreatureActionBase(creature, -1.0f, 0.0f, GetRandomAnimFromName(creature, "PROJECTILE_WEAPON_FIRE"), CSoundPair(), 0, 0)
    , PTarget(target)
    , DelayTimer(0)
    , PSpecialShotDef()
{
    ShotAccuracyPercentage = (float)PCreature->GetShotAccuracyPercentage();
    ShotDamageMultiplier = 1.0f;
    ShotBuildupTime = 1.0f;
    Decapitate = false;
}