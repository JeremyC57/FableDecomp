// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Name fix (agentNF6 2026-11-10): CCombatActionBase::FinishAction 0x00859A20 is protected virtual (?FinishAction@CCombatActionBase@@MAEXXZ, Ego_r.pdb / FableWin.pdb).
// Leaf: ?FinishAction@CCreatureAction_RockTrollFallToDeath@@UAEXXZ
#include "fable_compiler.h"
#define CTrollBattleDef CTrollBattleDefPdb
#include "engine/_quarantine/CTrollBattleDef.h"
#undef CTrollBattleDef
// CCreatureAction_RockTrollFallToDeath::FinishAction -- create fall explosion, make creature immune, then begin shake/explode action.
// Retail008C74F0,260bytes; nativeCombat114 with genuine81 slots, no extra leaf slots.
#define CDefClassBase CDefClassBasePdb
#include "engine/CDefClassBase.h"
#undef CDefClassBase
// Native combat action projection: base70 genuine slots; combat adds11 =81 slots.
// BaseA8 and Combat114; PDB baseB4/Combat12C. See actual headers and raw vtable audit.
#define CCreatureActionBase CCreatureActionBasePdb
#include "engine/CCreatureActionBase.h"
#undef CCreatureActionBase
#define CCombatActionBase CCombatActionBasePdb
#include "engine/_quarantine/CCombatActionBase.h"
#undef CCombatActionBase
#define CThing CThingPdb
#define CThingCreatureBase CThingCreatureBasePdb
#include "engine/_quarantine/CThing.h"
#include "engine/CThingCreatureBase.h"
#undef CThingCreatureBase
#undef CThing
#include "engine/CBaseObject.h"
#include "fable_string.h"
class CThing;class CThingCreatureBase;class CCreatureActionBase;class CTCWeaponTrail;
#include "engine/C3DVector.h"
class CSoundPair { public:long first,last;CSoundPair():first(0),last(0){}};
struct CBaseObjectPointer {CBaseObject* object;unsigned long refcount;};
struct CBaseIntelligentPointer {
 virtual ~CBaseIntelligentPointer();
 CBaseObjectPointer* PData;
 CBaseIntelligentPointer();
 CBaseObject* GetPItem()const;
 void SetPItem(CBaseObject*);
};
template<class T>class CIntelligentPointer:public CBaseIntelligentPointer { public:
 virtual ~CIntelligentPointer();
 CIntelligentPointer():CBaseIntelligentPointer(){}
 T* operator->()const{return static_cast<T*>(GetPItem());}
 T& operator*()const{return *static_cast<T*>(GetPItem());}
 operator T*()const{return static_cast<T*>(GetPItem());}
 bool IsValid()const{return GetPItem()&&!(static_cast<T*>(GetPItem())->DeadFlags&1);}
};
// Retail DeadFlags91 vs donor ThingStateA1: actual PDB containers add16 bytes before this flag.
// Creature view adds only the real native SetCurrentAction API; no additional fields touched here.
class CTCPhysicsBase;class CTCDExplosion;struct CDefLookup;
struct CInterfaceMap {
    struct Entry { long type; void* component; };
    Entry *Start,*Finish,*End;
    Entry* LowerBound(const long*); //40F020
};
class CThing:public CBaseObject { public:
    unsigned char BaseState[0x18];
    unsigned long UsingComponents[9];
    CInterfaceMap Components;
    unsigned char UpdateComponentsList[8];
    void* SerialisationSectionName;
    CTCDExplosion* PTCDriver;
    CTCPhysicsBase* PhysicsTC;
    void* PTCGraphicAppearance;
    long WorldFrameCreatedAt;
    unsigned long ThingTypeFlags;
    CDefLookup* PBaseDef;
    unsigned char LaterState[0x1d];
    unsigned char DeadFlags;
    const C3DVector& GetPos() const; //004C73D0 PhysicsTC+0C
    void Kill(bool); //004C9B80
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out,long key) {
        if(UsingComponents[key>>5]&(1UL<<(key&31))) {
            long type=key;
            CInterfaceMap* map=&Components;
            CInterfaceMap::Entry* it=map->LowerBound(&type);
            if(it==map->Finish || key<it->type) it=map->Finish;
            *out=(T*)it->component;return true;
        }
        return false;
    }
};
class CThingCreatureBase:public CThing { public:float GetHealthFraction()const; //006A4E40 currentB4/maxB0, max<=0 =>0
bool SetCurrentAction(const CCreatureActionBase&);}; //006644F0
// NF155 (q4412): class key V, as both PDBs spell CCreatureActionBase (?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z).
class __declspec(novtable) CCreatureActionBase { public:
    virtual ~CCreatureActionBase();
    virtual void Validate() const;
    virtual void EditUpdate(float elapsed);
    virtual void PerformAction() = 0;
    virtual void FinishAction();
    virtual bool IsPlayingAnimation() const;
    virtual long GetAnimDelayTime() const;
    virtual long GetAnimationIndex() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual long GetAnimationTransitionOutTime() const;
    virtual unsigned long GetAnimExtraFlags() const;
    virtual CCreatureActionBase* Clone() const = 0;
    virtual void Initialise();
    virtual bool IsStrikeEvent(long event) const;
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
    virtual void OnFrameUpdate(float elapsed);
    virtual bool IsQueuable() const;
    virtual bool IsActionReadyForInterruption() const;
    virtual bool IsActionReadyForInterruptionByMovement(const C3DVector& vector) const;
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
    virtual void SetHitter(const CThing& thing);
    virtual void SetHitDirection(C3DVector direction);
    virtual void SetHitPosition(C3DVector position);
    virtual CTCWeaponTrail* GetWeaponTrailUsedInStrikeAction(long& id) const;
    virtual float GetTotalTimeSeconds() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsToCauseRecoil() const;
    virtual bool IsAbleToBeAttacked() const;
    virtual bool IsPlayHitResponse() const;
    virtual bool IsPreventingNormalMovement() const;
    virtual bool IsPreventingLookTurning() const;
    virtual void OnBlowBlocked(bool blocked);
    virtual void OnFollowUpActionFailedToAdd();
    virtual void UpdateActionRunningTime();
    virtual bool IsDecapitatingAttack() const;
    virtual bool PreventSneaking() const;
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsUsingForcedMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void UpdateActionMoveToPos();
    virtual void InitialiseActionMovement();
    virtual float GetFrameUpdateTime() const;
    virtual float GetActionSpeedParameter() const;
    protected: virtual float GetActionStartRunningTimeSeconds() const; public:   // ?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ (Ego_r + FableWin; the self of 0x006923A0; NF515 F514-1, was public)
    virtual bool OverrideFaceWithDefault() const;
    virtual bool AllowsCombinationAnims() const;
    virtual bool CanAnimationTransitionOut() const;
    virtual void OnAnimationLoaded();
    virtual bool WaitForMeshToLoad() const;
    unsigned char    _pad_0x04[0x4];
    CIntelligentPointer<CThingCreatureBase> PCreature;
    long             TotalTime;
    long             ActionTime;
    long             AnimDelayTime;
    long             FramesRunning;
    long             InterruptionGroupID;
    long             InterruptionPriority;
    long             ActionID;
    unsigned char    PItemRemoved[0x8];
    long             Sounds_FirstSound;
    long             Sounds_LastSound;
    unsigned long    PlayingSoundID;
    float            RunningTimeSeconds;
    float            LastRunningTimeSeconds;
    long             StartFrame;
    long             PauseFrame;
    long             PauseTimer;
    float            AnimMovementStep_X;
    float            AnimMovementStep_Y;
    float            AnimMovementStep_Z;
    bool             AddedActionAnim;
    bool             Finished;
    bool             PerformedAction;
    bool             Initialised;
    long             NextMovementPosWorldFrame;
    float            NextMovementPos_X;
    float            NextMovementPos_Y;
    float            NextMovementPos_Z;
    CAnimationEntry* PAnimEntry_Data;
    CCPPointerInfo*  PAnimEntry_Info;
    CAnimationEntry* PPreceedingPAnimEntry_Data;
    CCPPointerInfo*  PPreceedingPAnimEntry_Info;
    unsigned char    ActionEvents[0xc];
    unsigned char    CutSceneEvents[0xc];
    unsigned char    DependentThings[0xc];
    CCreatureActionBase(long,long); //00693DC0
    CCreatureActionBase(const CCreatureActionBase& other); // native copy ctor @0x0062EBC0
    CCreatureActionBase(CThingCreatureBase* creature, const CSoundPair& sounds, long first, long second); // native @0x00693C70
};
struct __declspec(novtable) CCombatActionBase:CCreatureActionBase {
    virtual ~CCombatActionBase();
    virtual void PerformAction();
    protected: virtual void FinishAction(); public:
    virtual long GetAnimDelayTime() const;
    virtual long GetAnimationIndex() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual unsigned long GetAnimExtraFlags() const;
    virtual CCreatureActionBase* Clone() const;
    virtual void Initialise();
    virtual bool IsStrikeEvent(long event) const;
    virtual bool IsStrikeEventActive() const;
    virtual bool IsStrikeAction() const;
    virtual bool IsStrikeEventFinishedBeingActive() const;
    virtual bool IsVitalStrike() const;
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockCounter() const;
    virtual bool IsMeleeFlourish() const;
    virtual bool IsActionWithStrikeEventHelperName() const;
    virtual CCharString GetStrikeEventHelperName() const;
    virtual bool IsActionReadyForInterruption() const;
    virtual bool IsActionReadyForInterruptionByMovement(const C3DVector& vector) const;
    virtual bool IsBlockable() const;
    virtual CTCWeaponTrail* GetWeaponTrailUsedInStrikeAction(long& id) const;
    virtual float GetTotalTimeSeconds() const;
    virtual void OnBlowBlocked(bool blocked);
    virtual void UpdateActionRunningTime();
    virtual bool IsDecapitatingAttack() const;
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void UpdateActionMoveToPos();
    protected: virtual void InitialiseActionMovement(); public:   // ?InitialiseActionMovement@CCombatActionBase@@MAEXXZ (Ego_r + FableWin; NF515, was public: the F514-1 shape)
    virtual float GetFrameUpdateTime() const;
    virtual bool AllowsCombinationAnims() const;
    protected: virtual void OnAnimationLoaded(); public:   // ?OnAnimationLoaded@CCombatActionBase@@MAEXXZ (Ego_r + FableWin; NF515 item 3, was public: the vftable bound UAE)
    virtual C3DVector GetNextPos() const;
    virtual bool IsToUseRotationInAnimation() const;
    virtual bool IsToAlignWithGroundNormal() const;
    virtual bool IsToFaceTarget() const;
    virtual bool IsToFaceTargetAtStart() const;
    virtual C3DVector GetActionMovementVector() const;
    virtual bool IsToPerformActionOnStrike() const;
    virtual bool IsToHitProneThings() const;
    virtual float GetIsToFaceTargetCone() const;
    virtual float GetIsToFaceTargetMinDist() const;
    virtual float GetDamageMultiplier() const;
 CIntelligentPointer<CThing> PTarget;
 CIntelligentPointer<const CThing> PCameraPoint;
 CDefPointeeBase* PMeleeAbilityDef;
 void* StrikeEvents;
 long LastStrikeEventEndTime;float StrikeEventInterruptTime,StrikeEventResetComboTime;
 long MovementEventInterruptFrame;float StrikeSpeedVariationStartTime,StrikeSpeedVariationEndTime;
 bool HasStrikeEventInterrupt,HasStrikeEventResetCombo,HasMovementEventInterrupt,StrikeEventInterruptActive,MovementEventInterruptActive,PreferredFinalPosSet,HasPerformAction,SentMissedEvent,HasResetMeleeCombatAbilityEffects;
 long LastAnimStage;bool HitThing,HitCreature;long FrameUpdatePauseFrames;
 struct AnimationVector {CAnimationEntry** First;CAnimationEntry** Last;CAnimationEntry** End;} CombatAnimations;
 long ActiveStrikeEventIndex;CIntelligentPointer<CThing> LastWeaponUsedInStrike;C3DVector PreferredMovementVector;
 void SetCombatAnimation(const CCharString&); //008574D0
 CCombatActionBase(long); //00857E40
 CCombatActionBase(CThingCreatureBase*,CThing*,long,const CSoundPair&); //00857F30
 // NF123 (2026-11-20, q6404): creature by reference, Ego_r.pdb ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z (0x00858030; was PAV).
 CCombatActionBase(CThingCreatureBase& ,long,const CSoundPair&); //00858030
};


// Real native counted base prefix with Delete slot1; complete host PMF representation.
struct NativeCountedDef {
 struct VTable;const VTable* VPtr;unsigned long IVRefCount;
 void DeletingDestructor(unsigned long);void Delete()const;
 FABLE_FORCEINLINE void Release(){if(!--IVRefCount)(this->*GetDelete())();}
 typedef void(NativeCountedDef::*DeleteMethod)()const;
 DeleteMethod GetDelete()const;
};
struct NativeCountedDef::VTable {void(NativeCountedDef::*Destructor)(unsigned long);DeleteMethod Delete;};
inline NativeCountedDef::DeleteMethod NativeCountedDef::GetDelete()const{return VPtr->Delete;}
template<class T>struct DefPointer {
 T* Object;DefPointer():Object(0){} explicit DefPointer(T* p):Object(p){if(p)++p->IVRefCount;}
 DefPointer(const DefPointer& p):Object(p.Object){if(Object)++Object->IVRefCount;}
 FABLE_FORCEINLINE void Assign(const DefPointer& p){if(Object!=p.Object){if(Object){Object->Release();Object=0;}Object=p.Object;if(Object)++Object->IVRefCount;}}
 FABLE_FORCEINLINE void AssignObject(T* p){if(Object!=p){if(Object){Object->Release();Object=0;}Object=p;if(Object)++Object->IVRefCount;}}   // Assign's body on a raw pointee (NF517: the GetTrollBattle copy assigns from the shared CDefPointer local)
 ~DefPointer(){T* p=Object;if(p)p->Release();}
 T* operator->()const{return Object;}
};
class CTrollBattleDef:public NativeCountedDef { public:unsigned char DefinitionState[0x34];float GroundPoundSpeedMultiplierStart,GroundPoundSpeedMultiplierEnd,AttackPosPredictiveness,PercentageChanceToUseSecondaryShotType;long SecondaryShotType;float MinLaughDistance,MaxTimeBetweenKnockdownAndBoast;long DeathExplosionIndex,FallDownExplosionIndex;};
struct DefinitionSubDefInfo {long GlobalIndex;long Flags;};
struct DefinitionString {long TablePos;};
struct CDefLookup:NativeCountedDef {
 unsigned char ResourceState[0x14];void* PDefManager;long GlobalIndex;bool DefaultValsApplied;
 bool GetTrollBattle(DefPointer<CTrollBattleDef>*)const; //008C78F0
 void DeletingDestructor(unsigned long);void Delete()const;bool UnloadResource();unsigned long GetUnloadableMemory()const;
 bool IsResourceLoaded()const;void OnResourceLoaded();bool CanAbortResourceLoad(long)const;void OnResourceLoadAborted();unsigned long GetDebugMemoryInUse()const;void ResetDebugMemoryInUse();
 DefinitionString GetInstantiationName()const;void SetInstantiationName(DefinitionString);void AddSubDef(const CCharString&,long,long);void RemoveSubDef(const CCharString&);
 const DefinitionSubDefInfo* GetPSubDefInfo(const CCharString&)const;
};
struct DefinitionVTable:NativeCountedDef::VTable {
 bool(CDefLookup::*UnloadResource)();unsigned long(CDefLookup::*GetUnloadableMemory)()const;
 bool(CDefLookup::*IsResourceLoaded)()const;void(CDefLookup::*OnResourceLoaded)();bool(CDefLookup::*CanAbortResourceLoad)(long)const;void(CDefLookup::*OnResourceLoadAborted)();unsigned long(CDefLookup::*GetDebugMemoryInUse)()const;void(CDefLookup::*ResetDebugMemoryInUse)();
 DefinitionString(CDefLookup::*GetInstantiationName)()const;void(CDefLookup::*SetInstantiationName)(DefinitionString);void(CDefLookup::*AddSubDef)(const CCharString&,long,long);void(CDefLookup::*RemoveSubDef)(const CCharString&);
 const DefinitionSubDefInfo*(CDefLookup::*GetPSubDefInfo)(const CCharString&)const;
};
// NF517 (R516-1 route b): the copy's manager call and its converting local on the shared retail def handle, in the landed
//   0x008C78F0 GetSubDef<CTrollBattleDef> form: the manager's CDefPointer<CDefClassBase> temporary converts (template ctor, addref)
//   into a CDefPointer<const CDefClassBase> local and is released; *out is assigned from the local; the local's destructor releases.
//   0x009ADA10 = ?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z (Ego_r / FableWin; was the
//   stand-in ?GetPDefFromGlobalIndex@DefinitionManagerAPI@@QAE?AU?$DefPointer@VCTrollBattleDef@@@@J@Z).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
class CDefClassBase;
class CDefinitionManager {
    friend struct CDefLookup;
protected:
    CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long index);   // 0x009ADA10 (protected non-const overload; hidden result pointer)
};
#pragma auto_inline(off)
bool CDefLookup::GetTrollBattle(DefPointer<CTrollBattleDef>* out)const {
 const DefinitionSubDefInfo* info;
 {CCharString type("CTrollBattleDef",-1);info=(this->*static_cast<const DefinitionVTable*>(VPtr)->GetPSubDefInfo)(type);}
 if(info){
  CDefPointer<const CDefClassBase> def=static_cast<CDefinitionManager*>(PDefManager)->GetPDefFromGlobalIndex(info->GlobalIndex);
  out->AssignObject(reinterpret_cast<CTrollBattleDef*>(def.Object));
  return true;
 }
 return false;
}
#pragma auto_inline(on)

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x0080C460 ?Create@CTCDExplosion@@SIPAVCThing@@JABVC3DVector@@@Z (was ?CreateExplosion@@YIPAVCThing@@JABVC3DVector@@@Z)
class CTCDExplosion { public:void SetThingAsImmune(CThing&); public: static CThing* __fastcall Create(long, C3DVector const&); }; //0080CBF0 ?SetThingAsImmune@CTCDExplosion@@QAEXAAVCThing@@@Z pushes intelligent pointer to ImmuneThings native60 (PDB68)
class CCreatureAction_RockTrollFallToDeath:public CCombatActionBase { public:
    virtual ~CCreatureAction_RockTrollFallToDeath();
    virtual CCreatureActionBase* Clone()const;
    virtual void Initialise();
    virtual void FinishAction();
 CCreatureAction_RockTrollFallToDeath(); //006F57F0 default base857E40(250)
};
class CCreatureAction_RockTrollShakeAndExplode:public CCombatActionBase { public:
    virtual CCreatureActionBase* Clone()const;
    virtual void Initialise();
    virtual void FinishAction();
 FABLE_FORCEINLINE CCreatureAction_RockTrollShakeAndExplode(CThingCreatureBase* actor):CCombatActionBase(*actor,250,CSoundPair()){} //008C7BB0
};
void CCreatureAction_RockTrollFallToDeath::FinishAction(){
 DefPointer<CTrollBattleDef> battle;
 if(DefPointer<CDefLookup>(PCreature->PBaseDef)->GetTrollBattle(&battle)&&battle->FallDownExplosionIndex>0){
  CThing* explosion=CTCDExplosion::Create(battle->FallDownExplosionIndex,PCreature->GetPos());
  if(explosion&&(explosion->UsingComponents[2]&2)){
   CTCDExplosion* driver=explosion->PTCDriver;driver->SetThingAsImmune(*PCreature);
  }
 }
 CCombatActionBase::FinishAction();
 PCreature->SetCurrentAction(CCreatureAction_RockTrollShakeAndExplode(PCreature));
}