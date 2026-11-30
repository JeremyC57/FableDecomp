// CCreatureActionBase::InitialiseActionMovement() -- divide animation displacement over usable frames or resolve diagnostic name and zero movement.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Leaf: ?InitialiseActionMovement@CCreatureActionBase@@MAEXXZ
// Name fix (NF515, F514-3 / SLOTS_CAB slot 61): the local model declared the member public non-virtual (QAE); retail vftable
//   0x01259D24 slot 61 (one index in all 102 tables that hold 0x00692C80, all CCreatureActionBase descendants) and both PDBs give the
//   protected virtual ?InitialiseActionMovement@CCreatureActionBase@@MAEXXZ. The local model already has its vptr; the TU defines no
//   ctor / dtor, so no table is emitted and only the self's letters change.
// Retail00692C80 length301. Actual actionVT1259D24 slots6 GetAnimDelayTime692460/7 GetAnimationIndex692870.
// World+3C is PMainMeshBank (not AnimationManager); A242C0 is CMeshDataBank::PeekAnimation PDBB60570.
#define CCreatureActionBase CCreatureActionBase_PDB
#include "engine/CCreatureActionBase.h"
#undef CCreatureActionBase
#define CWorld CWorld_PDB
#include "engine/CWorld.h"
#undef CWorld
#define CThingCreatureBase CThingCreatureBase_PDB
#include "engine/CThingCreatureBase.h"
#undef CThingCreatureBase
#define CMeshDataBank CMeshDataBank_PDB
#include "engine/CMeshDataBank.h"
#undef CMeshDataBank
#define CBankFile CBankFile_PDB
#include "engine/CBankFile.h"
#undef CBankFile
#define C3DAnimationInfo C3DAnimationInfo_PDB
#include "engine/C3DAnimationInfo.h"
#undef C3DAnimationInfo
#include "engine/CMeshDataBankEntry.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
struct CRetailString:CCharString {CRetailString(const char*,long);CRetailString(const CRetailString&);}; //native99EBF0/99EC30, actual shared storage and destructor
class CBankFile:public CBankFile_PDB { public:CRetailString GetEntrySymbol(unsigned long)const;}; //009CC1D0 native const/byvalue string ABI
class C3DAnimationInfo:public CMeshDataBankEntry { public:CRetailString GetName()const;};
class CMeshDataBank:public CBankFile { public:const C3DAnimationInfo* PeekAnimation(unsigned long)const;}; //00A242C0
inline CRetailString C3DAnimationInfo::GetName()const{return Bank->GetEntrySymbol(Index);}
class CWorld { public:unsigned char _beforeMainMeshBank[0x3c];CMeshDataBank* PMainMeshBank;};
class CThingCreatureBase { public:
 C3DVector GetAnimMovementVector(long)const; //006626E0
 CWorld* GetWorld()const; //004C7AB0
};
struct CBaseIntelligentPointer {virtual ~CBaseIntelligentPointer();void* PData;CThingCreatureBase* GetPItem()const;}; //00A01B50
class CCreatureActionBase { public:
 virtual ~CCreatureActionBase(); //0062ED20 deleting
 virtual void Validate(); //0099A400
 virtual void EditUpdate(float); //00692DB0
 virtual void PerformAction()=0;
 virtual void FinishAction(); //00694430
 virtual bool IsPlayingAnimation()const; //00692850
 virtual long GetAnimDelayTime()const; //00692460
 virtual long GetAnimationIndex()const; //00692870
 void* IntelligentPointer;CBaseIntelligentPointer PCreature;
 long TotalTime,ActionTime,AnimDelayTime,FramesRunning,InterruptionGroupID,InterruptionPriority,ActionID;
 CBaseIntelligentPointer PItemRemoved;long FirstSound,LastSound;unsigned long PlayingSoundID;
 float RunningTimeSeconds,LastRunningTimeSeconds;long StartFrame,PauseFrame,PauseTimer;C3DVector AnimMovementStep;
 protected: virtual void InitialiseActionMovement(); //00692C80 slot 61: ?InitialiseActionMovement@CCreatureActionBase@@MAEXXZ (Ego_r + FableWin)
};
FABLE_STATIC_ASSERT(offsetof(CCreatureActionBase,AnimMovementStep)==0x54);
void CCreatureActionBase::InitialiseActionMovement(){
 long animation=GetAnimationIndex();long delay=GetAnimDelayTime();long frames=TotalTime-StartFrame-delay;
 C3DVector movement=PCreature.GetPItem()->GetAnimMovementVector(animation);
 if(frames){float inverse=1.0f/(float)frames;AnimMovementStep=movement*inverse;return;}
 long diagnosticAnimation=GetAnimationIndex();
 CMeshDataBank* bank=PCreature.GetPItem()->GetWorld()->PMainMeshBank;
 const C3DAnimationInfo* info=bank->PeekAnimation(diagnosticAnimation);
 CRetailString name=info?info->GetName():CRetailString("UNKNOWN",-1);
 AnimMovementStep.X=AnimMovementStep.Y=AnimMovementStep.Z=0.0f;
}