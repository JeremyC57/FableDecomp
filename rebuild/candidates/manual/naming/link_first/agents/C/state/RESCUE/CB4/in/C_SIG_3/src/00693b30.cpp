// CCreatureActionBase::CCreatureActionBase(CThingCreatureBase&,float,float,const CAnimationEntry&,const CSoundPair&,long,long) -- initialise action and supplied animation.
// Native 0x00693B30 size305; donor vectors/maps16 versus native12 account for tail difference.
// Authentic polymorphic base and typed pointer destructors; no substitute vtable slots.
// Leaf: ??0CCreatureActionBase@@
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define CCreatureActionBase CCreatureActionBase_PDB
#include "engine/CCreatureActionBase.h"
#undef CCreatureActionBase
#include "fable_string.h"
#include <stdlib.h>
class CTCWeaponTrail;
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "engine/CThingCreatureBase.h"
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CIntelligentPointer.h"
// CIntelligentPointer<CThing> has the table 0x01238C6C, CIntelligentPointer<CThingCreatureBase> 0x0123E7D8. The constructor 0x00668B60 of the second is
// built for speed; its table takes the deleting destructor 0x004D6915, which is built for size.
template<> inline CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer(CThingCreatureBase* pointer) { SetPointer(pointer); }
#pragma optimize("s", on)
template CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer(CThingCreatureBase*);
#pragma optimize("", on)
class CAnimationEntry { public:
 long BankIndex; unsigned long AnimName,GroupName; void* Components;
 CAnimationEntry(long,long,long,long); //0x005DED00
};
struct CAnimationEntryPointer {
 CAnimationEntry* Data; CCPPointerInfo* Info;
 CAnimationEntryPointer():Data(0),Info(0){}
 void Reset(CAnimationEntry*); //0x00696830
};
class CSoundPair { public:
 long FirstSound,LastSound;
 CSoundPair():FirstSound(0),LastSound(0){}
};
// Native VC6 vector control block, 3 pointers; element storage is external.
struct CActionEventPointer {void* Data; CCPPointerInfo* Info;};
template<class T> struct CActionVector {
 struct CEndStorage {T* End;CEndStorage():End(0){}};
 T* First; T* Last; CEndStorage Storage;
 CActionVector():First(0),Last(0){}
};
struct CCutSceneEventNode {
 unsigned char Color;
 CCutSceneEventNode* Parent; CCutSceneEventNode* Left; CCutSceneEventNode* Right;
 long Key; CCharString Value;
};
struct CCutSceneEventMap {
 CCutSceneEventNode* Head; unsigned long Count; unsigned char Allocator;
 CCutSceneEventMap():Head(0) {
  Head=(CCutSceneEventNode*)malloc(sizeof(CCutSceneEventNode)); //0x00BFEA0E
  Count=0; Head->Color=0; Head->Parent=0; Head->Left=Head; Head->Right=Head;
 }
};
extern long g_NextCreatureActionID; //0x013BA8B4
class CCreatureActionBase : public CBaseObject { public:
    virtual ~CCreatureActionBase(); // native slot0 0062ED20
    virtual void EditUpdate(float elapsed); // native slot2 00692DB0
    virtual void PerformAction() = 0; // native slot3 00BFEA08
    virtual void FinishAction(); // native slot4 00694430
    virtual bool IsPlayingAnimation() const; // native slot5 00692850
    virtual long GetAnimDelayTime() const; // native slot6 00692460
    virtual long GetAnimationIndex() const; // native slot7 00692870
    virtual long GetAnimationTransitionInTime() const; // native slot8 006929C0
    virtual long GetAnimationTransitionOutTime() const; // native slot9 006924C0
    virtual unsigned long GetAnimExtraFlags() const; // native slot10 006924D0
    virtual CCreatureActionBase* Clone() const = 0; // native slot11 00BFEA08
    virtual void Initialise(); // native slot12 00694D10
    virtual bool IsStrikeEvent(long event) const; // native slot13 006924E0
    virtual bool IsStrikeEventActive() const; // native slot14 006924F0
    virtual bool IsStrikeAction() const; // native slot15 00692500
    virtual bool IsPartOfComboChain() const; // native slot16 006926B0
    virtual bool IsStrikeEventFinishedBeingActive() const; // native slot17 00692510
    virtual bool IsVitalStrike() const; // native slot18 00692530
    virtual bool IsKnockdownStrike() const; // native slot19 00692520
    virtual bool IsBlockCounter() const; // native slot20 006926C0
    virtual bool IsMeleeFlourish() const; // native slot21 006926D0
    virtual bool IsActionWithStrikeEventHelperName() const; // native slot22 006926E0
    virtual CCharString GetStrikeEventHelperName() const; // native slot23 006926F0
    virtual bool IsOverrideableByActionOfSamePriority() const; // native slot24 00692540
    virtual void OnFrameUpdate(float elapsed); // native slot25 00692550
    virtual bool IsQueuable() const; // native slot26 00692560
    virtual bool IsActionReadyForInterruption() const; // native slot27 00692570
    virtual bool IsActionReadyForInterruptionByMovement(const C3DVector& vector) const; // native slot28 00692710
    virtual bool IsBlockable() const; // native slot29 00692580
    virtual bool IsAffectedByHaste() const; // native slot30 00692720
    virtual bool IsAffectedByHeroStats() const; // native slot31 00692730
    virtual bool IsPhysicsPushableByHero() const; // native slot32 00692740
    virtual bool IsAlwaysPhysicsPushableBySelfAvoidance() const; // native slot33 00692750
    virtual bool IsAlwaysUseAnimationMovement() const; // native slot34 00692760
    virtual bool IsClearingMovementVector() const; // native slot35 00692770
    virtual bool IsToHaveEmptyHands() const; // native slot36 00692780
    virtual bool IsToReplaceItemIfRemoved() const; // native slot37 00692790
    virtual bool IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const; // native slot38 006927A0
    virtual bool IsPreventingQuickAccessItemUsage() const; // native slot39 006927B0
    virtual void SetHitter(const CThing& thing); // native slot40 006927C0
    virtual void SetHitDirection(C3DVector direction); // native slot41 006927D0
    virtual void SetHitPosition(C3DVector position); // native slot42 006927E0
    virtual CTCWeaponTrail* GetWeaponTrailUsedInStrikeAction(long& id) const; // native slot43 00692590
    virtual float GetTotalTimeSeconds() const; // native slot44 00692960
    virtual bool IsToEvadeAllHits() const; // native slot45 00692630
    virtual bool IsToCauseRecoil() const; // native slot46 00692640
    virtual bool IsAbleToBeAttacked() const; // native slot47 00692650
    virtual bool IsPlayHitResponse() const; // native slot48 00692660
    virtual bool IsPreventingNormalMovement() const; // native slot49 00692A20
    virtual bool IsPreventingLookTurning() const; // native slot50 00692670
    virtual void OnBlowBlocked(bool blocked); // native slot51 006927F0
    virtual void OnFollowUpActionFailedToAdd(); // native slot52 00692800
    virtual void UpdateActionRunningTime(); // native slot53 00692480
    virtual bool IsDecapitatingAttack() const; // native slot54 00692810
    virtual bool PreventSneaking() const; // native slot55 00692820
    protected: virtual void FrameUpdate(); // native slot56 00694020 // NF266: slots 56-69 protected (Ego_r + FableWin MAE / MBE; engine/CCreatureActionBase.h)
    virtual bool IsUsingAnimationMovement() const; // native slot57 00692680
    virtual bool IsUsingForcedMovement() const; // native slot58 00692690
    virtual bool IsMovementUsingPhysics() const; // native slot59 006926A0
    virtual void UpdateActionMoveToPos(); // native slot60 00692B30
    virtual void InitialiseActionMovement(); // native slot61 00692C80
    virtual float GetFrameUpdateTime() const; // native slot62 00692BC0
    virtual float GetActionSpeedParameter() const; // native slot63 00692C30
    virtual float GetActionStartRunningTimeSeconds() const; // native slot64 006923A0
    virtual bool OverrideFaceWithDefault() const; // native slot65 00692880
    virtual bool AllowsCombinationAnims() const; // native slot66 00692890
    virtual bool CanAnimationTransitionOut() const; // native slot67 006928B0
    virtual void OnAnimationLoaded(); // native slot68 00692830
    virtual bool WaitForMeshToLoad() const; // native slot69 00692840
 public: CIntelligentPointer<CThingCreatureBase> PCreature;
 long TotalTime,ActionTime,AnimDelayTime,FramesRunning,InterruptionGroupID,InterruptionPriority,ActionID;
 CIntelligentPointer<CThing> PItemRemoved;
 CSoundPair Sounds;
 unsigned long PlayingSoundID;
 float RunningTimeSeconds,LastRunningTimeSeconds;
 long StartFrame,PauseFrame,PauseTimer;
 float AnimMovementStep_X,AnimMovementStep_Y,AnimMovementStep_Z;
 bool AddedActionAnim,Finished,PerformedAction,Initialised;
 long NextMovementPosWorldFrame;
 float NextMovementPos_X,NextMovementPos_Y,NextMovementPos_Z;
 CAnimationEntryPointer PAnimEntry,PPreceedingPAnimEntry;
 CActionVector<CActionEventPointer> ActionEvents;
 CCutSceneEventMap CutSceneEvents;
 CActionVector<CIntelligentPointer<CThing> > DependentThings;
 CCreatureActionBase(CThingCreatureBase&,float,float,const CAnimationEntry&,const CSoundPair&,long,long);
 protected:
 void SetAnimation(const CAnimationEntry&,float,float); //0x00693030
 public:
};
FABLE_STATIC_ASSERT(sizeof(CCreatureActionBase)==0xA8);
FABLE_STATIC_ASSERT(offsetof(CCreatureActionBase,CutSceneEvents)==0x90);
CCreatureActionBase::CCreatureActionBase(CThingCreatureBase& owner,float duration,float fraction,const CAnimationEntry& entry,const CSoundPair& sounds,long group,long priority)
 :PCreature(&owner),TotalTime(1),ActionTime(1),AnimDelayTime(0),FramesRunning(0),InterruptionGroupID(group),InterruptionPriority(priority),ActionID(0),
 Sounds(sounds),PlayingSoundID(0),RunningTimeSeconds(0),LastRunningTimeSeconds(0),StartFrame(0),PauseFrame(-1),PauseTimer(-1),
 AddedActionAnim(false),Finished(false),PerformedAction(false),Initialised(false),NextMovementPosWorldFrame(0)
{
 SetAnimation(entry,duration,fraction);
 ActionID=g_NextCreatureActionID;
 ++g_NextCreatureActionID;
}