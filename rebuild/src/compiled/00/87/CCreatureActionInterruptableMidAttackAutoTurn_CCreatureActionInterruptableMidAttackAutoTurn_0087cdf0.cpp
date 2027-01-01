// CCreatureAction_InterruptableMidAttackAutoTurn::CCreatureAction_InterruptableMidAttackAutoTurn(CThingCreatureBase& creature, CThing& target, const CThing* weapon, const C3DVector& requiredFacing, const CDefPointer<const CMeleeCombatAbilityDef>& meleeAbility) -- combat action (priority 0x96, no sounds) that remembers the facing to turn to and the weapon, and takes the melee ability def
// Leaf: ??0CCreatureAction_InterruptableMidAttackAutoTurn@@QAE@AAVCThingCreatureBase@@AAVCThing@@PBV2@ABVC3DVector@@ABV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@Z
// Plan phase 5 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the local map's CArray member Data is the header's CArray base (Ego_r: CVectorMap derives CArray<pair<K,V> >): Data.end() / begin() / size() read through the base; the local same-TU LowerBound bodies removed (the header defines the same-TU noinline bodies).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0087CDF0, 201 bytes, thiscall, `ret 0x14`.
// Identity (proven): stores vtable 0x012778CC (.?AVCCreatureAction_InterruptableMidAttackAutoTurn@@); the parameter list is one of the
//   two Ego_r.pdb / FableWin.pdb constructors (the five-argument one calls the CThing& base, the four-argument one the creature-only base).
// Callees: CCombatActionBase::CCombatActionBase 0x00857F30 (CThingCreatureBase&, CThing&, long, const CSoundPair&), CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10,
//   CBaseIntelligentPointer::SetPItem(CBaseObject*) 0x00A01B90, CIVCountedPointeeBase::Delete() const (virtual slot 1);
//   CIntelligentPointer<const CThing> vtable 0x01237F1C.
// Layout: Ego_r RequiredFacing C3DVector (+0x114 retail), PWeapon CIntelligentPointer<const CThing> (+0x120), PerformedStrikeEnd
//   (+0x128); CCombatActionBase::PMeleeAbilityDef CDefPointer<const CMeleeCombatAbilityDef> (+0xB8 retail, Ego_r +0xC4).
// Shape: the def goes through the inline protected CCombatActionBase::SetPMeleeAbility(CDefPointer<...>) (PDB: by value), which is
//   retail's copy / assign / release sequence.
// ---- Shared model (retail layouts; names from Ego_r.pdb / FableWin.pdb) ----
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_compiler.h"
class CBaseObject;
class CBaseObjectPointer;
class CTCBase;
class CTCPhysicsBase;
#pragma pack(push, 1)   // C3DVector has alignment 1: Ego_r puts CCreatureAction_ProjectileCrouch::FacePos at +301, size 316
#include "engine/C3DVector.h"
#include "engine/CBaseObject.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;
#pragma pack(pop)
enum ETCInterfaceType { ETCInterfaceType_Force32 = 0x7fffffff };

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
class CIVCountedPointeeBase {
public:
    virtual ~CIVCountedPointeeBase();                            // 0
    virtual void Delete() const;                                 // 1
    void AddRef() const { ++IVRefCount; }
    long Release() const
    {
        long count = --IVRefCount;
        if (count == 0)
            Delete();
        return count;
    }
    mutable long IVRefCount;                                     // +0x04
};
template <class T> class CDefPointer {
public:
    T* Object;
    CDefPointer() : Object(0) { }
    CDefPointer(const CDefPointer& other) : Object(other.Object) { if (Object) Object->AddRef(); }
    ~CDefPointer() { if (Object) Object->Release(); }
    void Release()
    {
        if (Object) {
            Object->Release();
            Object = 0;
        }
    }
    CDefPointer& operator=(const CDefPointer& other)
    {
        if (Object != other.Object) {
            Release();
            Object = other.Object;
            if (Object)
                Object->AddRef();
        }
        return *this;
    }
    T* operator->() const { return Object; }
    T& operator*() const { return *Object; }
};
class CResource : public CIVCountedPointeeBase {
public:
    virtual bool UnloadResource();                               // 2
    virtual unsigned long GetUnloadableMemory() const;           // 3
    virtual bool IsResourceLoaded() const;                       // 4
    virtual void OnResourceLoaded();                             // 5
    virtual bool CanAbortResourceLoad(long reason) const;        // 6
    virtual void OnResourceLoadAborted();                        // 7
    virtual unsigned long GetDebugMemoryInUse() const;           // 8
    virtual void ResetDebugMemoryInUse();                        // 9
    unsigned char _pad08[0x1C - 0x08];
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
class CThing {                                                   // partial view, retail offsets
public:
    typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > TCMap;
    // CThing vtable: slot 0 is the virtual destructor; slots 1-76 are placeholders (not called here, names not modelled);
    // CThingCreatureBase::IsPlayerCharacter is slot 77.
    virtual ~CThing();
    virtual void ThingVSlot01(); virtual void ThingVSlot02(); virtual void ThingVSlot03(); virtual void ThingVSlot04(); virtual void ThingVSlot05(); virtual void ThingVSlot06();
    virtual void ThingVSlot07(); virtual void ThingVSlot08(); virtual void ThingVSlot09(); virtual void ThingVSlot10(); virtual void ThingVSlot11(); virtual void ThingVSlot12();
    virtual void ThingVSlot13(); virtual void ThingVSlot14(); virtual void ThingVSlot15(); virtual void ThingVSlot16(); virtual void ThingVSlot17(); virtual void ThingVSlot18();
    virtual void ThingVSlot19(); virtual void ThingVSlot20(); virtual void ThingVSlot21(); virtual void ThingVSlot22(); virtual void ThingVSlot23(); virtual void ThingVSlot24();
    virtual void ThingVSlot25(); virtual void ThingVSlot26(); virtual void ThingVSlot27(); virtual void ThingVSlot28(); virtual void ThingVSlot29(); virtual void ThingVSlot30();
    virtual void ThingVSlot31(); virtual void ThingVSlot32(); virtual void ThingVSlot33(); virtual void ThingVSlot34(); virtual void ThingVSlot35(); virtual void ThingVSlot36();
    virtual void ThingVSlot37(); virtual void ThingVSlot38(); virtual void ThingVSlot39(); virtual void ThingVSlot40(); virtual void ThingVSlot41(); virtual void ThingVSlot42();
    virtual void ThingVSlot43(); virtual void ThingVSlot44(); virtual void ThingVSlot45(); virtual void ThingVSlot46(); virtual void ThingVSlot47(); virtual void ThingVSlot48();
    virtual void ThingVSlot49(); virtual void ThingVSlot50(); virtual void ThingVSlot51(); virtual void ThingVSlot52(); virtual void ThingVSlot53(); virtual void ThingVSlot54();
    virtual void ThingVSlot55(); virtual void ThingVSlot56(); virtual void ThingVSlot57(); virtual void ThingVSlot58(); virtual void ThingVSlot59(); virtual void ThingVSlot60();
    virtual void ThingVSlot61(); virtual void ThingVSlot62(); virtual void ThingVSlot63(); virtual void ThingVSlot64(); virtual void ThingVSlot65(); virtual void ThingVSlot66();
    virtual void ThingVSlot67(); virtual void ThingVSlot68(); virtual void ThingVSlot69(); virtual void ThingVSlot70(); virtual void ThingVSlot71(); virtual void ThingVSlot72();
    virtual void ThingVSlot73(); virtual void ThingVSlot74(); virtual void ThingVSlot75(); virtual void ThingVSlot76();
    unsigned char      _pad04[0x20 - 0x04];
    unsigned long      UsingComponents[9];                       // +0x20 std::bitset<274>
    TCMap              Components;                               // +0x44
    unsigned char      UpdateComponentsList[4];                  // +0x54 std::list<CTCBase*>
    unsigned char      SerialisationSectionName[4];              // +0x58 CCharString
    void*              PTCDriver;                                // +0x5C CTCDriverBase*
    CTCPhysicsBase*    PhysicsTC;                                // +0x60
    void*              PTCGraphicAppearance;                     // +0x64
    long               WorldFrameCreatedAt;                      // +0x68
    unsigned long      ThingTypeFlags;                           // +0x6C
    CDefPointer<const CThingBaseDef> PBaseDef;                   // +0x70
    unsigned char      _pad74[0x90 - 0x74];
    signed char        PlayerNumber;                             // +0x90
    unsigned char      Dead : 1;                                 // +0x91 bit 0
    bool IsDead() const { return Dead; }
    const CThingBaseDef& PeekBaseDef() const { return *PBaseDef; }
    unsigned long GetPlayerNumber() const { return PlayerNumber; }
    const C3DVector& GetPos() const;                             // 0x004C73D0
    long GetJoystickDeviceNumber() const;                        // 0x004C7CA0
    CTCPhysicsBase* GetPhysicsTC() { return PhysicsTC; }         // inline (Ego_r ?GetPhysicsTC@CThing@@QAEPAVCTCPhysicsBase@@XZ)
    const CTCPhysicsBase* GetPhysicsTC() const { return PhysicsTC; }
    bool HasTC(ETCInterfaceType type) const
    {
        if (UsingComponents[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    template <class T> FABLE_FORCEINLINE bool GetTC(T** out)
    {
        if (!HasTC(T::StatGetInterfaceType()))
            return false;
        ETCInterfaceType key = T::StatGetInterfaceType();
        TCMap* map = &Components;
        TCMap::value_type* it = map->LowerBound(key);
        if (it == map->end() || T::StatGetInterfaceType() < it->first)
            it = map->end();
        *out = (T*)it->second;
        return true;
    }
    template <class T> FABLE_FORCEINLINE bool PeekTC(const T** out) const
    {
        if (!HasTC(T::StatGetInterfaceType()))
            return false;
        ETCInterfaceType key = T::StatGetInterfaceType();
        const TCMap* map = &Components;
        const TCMap::value_type* it = map->LowerBound(key);
        if (it == map->end() || T::StatGetInterfaceType() < it->first)
            it = map->end();
        *out = (const T*)it->second;
        return true;
    }
};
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

class CBaseIntelligentPointer {                                  // vptr + PData (8 bytes)
public:
    CBaseIntelligentPointer();                                   // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                          // 0x00A01C10
    CBaseObject* GetPItem() const;                               // 0x00A01B50
    void SetPItem(CBaseObject* item);                            // 0x00A01B90
    CBaseObjectPointer* PData;                                   // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    CIntelligentPointer() { }
    explicit CIntelligentPointer(T* item) { SetPItem((CBaseObject*)item); }
    T* Get() const { return (T*)GetPItem(); }
    T* operator->() const { return (T*)GetPItem(); }
    T& operator*() const { return *(T*)GetPItem(); }
};

class CCreatureActionBase : public CBaseObject {   // retail sizeof 0xA8 (Ego_r 0xB4: three STL containers)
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
class CCharString {
public:
    CCharString(const char* text, long length = -1);             // 0x0099EBF0
    ~CCharString();                                              // 0x0099EAE0
    CCharStringData* PStringData;
};
class CSoundPair {
public:
    CSoundPair() : FirstSound(0), LastSound(0) { }
    long FirstSound;                                             // +0x00
    long LastSound;                                              // +0x04
};
class CMeleeCombatAbilityDef : public CDefClassBase { };
class CCombatActionBase : public CCreatureActionBase {   // retail sizeof 0x114 (Ego_r 0x12C)
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CCombatActionBase();                            // 0x0062E900, out of line: it also destroys the members at +0xBC, +0xF0 and +0x100, which this model keeps as raw bytes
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
class CCreatureAction_InterruptableMidAttackAutoTurn : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual bool IsAbleToBeAttacked() const;
    virtual bool IsToCauseRecoil() const;
    virtual bool IsToEvadeAllHits() const;
    virtual void FrameUpdate();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual bool IsToPerformActionOnStrike() const;
    virtual bool IsToFaceTarget() const;
    virtual CCreatureActionBase *Clone() const;

public:
    CCreatureAction_InterruptableMidAttackAutoTurn(CThingCreatureBase& creature, CThing& target, const CThing* weapon, const C3DVector& requiredFacing,
    const CDefPointer<const CMeleeCombatAbilityDef>& meleeAbility);
    C3DVector                         RequiredFacing;            // +0x114
    CIntelligentPointer<const CThing> PWeapon;                   // +0x120
    bool                              PerformedStrikeEnd;        // +0x128
};

CCreatureAction_InterruptableMidAttackAutoTurn::CCreatureAction_InterruptableMidAttackAutoTurn(CThingCreatureBase& creature, CThing& target, const CThing* weapon, const C3DVector& requiredFacing,
    const CDefPointer<const CMeleeCombatAbilityDef>& meleeAbility)
    : CCombatActionBase(creature, target, 0x96, CSoundPair()), RequiredFacing(requiredFacing), PWeapon(weapon), PerformedStrikeEnd(false)
{
    SetPMeleeAbility(meleeAbility);
}
