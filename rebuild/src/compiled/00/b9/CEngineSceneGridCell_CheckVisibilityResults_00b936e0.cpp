// CEngineSceneGridCell::CheckVisibilityResults -- retain visible primitives and detach newly visible group primitives. Retail00b936e0 complete181bytes; ignored args preserve ABI. Shared fields native, calleeB2FAC0 occluded count, B8FE60 remove, B92450 delete group. Shared flattened primitive headers restore native fields; virtual-only interface restores slot27. No cell/handle header. Callee00b2fa40 resets occlusion record through manager01436e58.
// Leaf: ?CheckVisibilityResults@CEngineSceneGridCell@@AAE_NW4EEngineOcclusionLayer@@KK_N@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb, the spelling engine/CEngineSceneGridCell.h declares (NF533-1): private, the layer
//   an EEngineOcclusionLayer from engine/EEngineOcclusionLayer.h (R489-3; was long). Was
//   ?CheckVisibilityResults@CEngineSceneGridCell@@QAE_NJKK_N@Z.
// Naming (wfr3 C03 u26): the list removal 0x00B8FE60 binds its PDB spelling ?RemoveFromList@CEngineInternalPrimitiveBase@@QAEXXZ (its own row's
//   self), declared by engine/CEngineInternalPrimitiveBase.h under FABLE_RETAIL_SCENEGRID_VISIBILITY_PASS27 (the landed 0x00B92950 opt-in);
//   was the row-local stand-in CPrimitiveMethods::RemoveFromList. The PASS27 declaration lives in the header's attached branch
//   (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED, as 0x00B92950), whose private NextPrimitive is read through the PDB getter
//   GetNextPrimitive (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_NEXT_PASS23).
#include "fable_compiler.h"
#include "engine/EEngineOcclusionLayer.h"
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER_OCCLUDED
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER_SET
#ifndef _MSC_VER
#define __forceinline inline
class CEngineSceneGridCell;
class CEngineInternalPrimitiveBase { public:void* __vftable;unsigned char _pad_0x04[sizeof(long)],_pad_0x08[sizeof(long)];unsigned long EnginePrimitiveFlags;float AlphaMipBias,FadeDistance_FadeBeginDistance,FadeDistance_MaxDrawDistance;unsigned long OcclusionLayerBitMask;CEngineSceneGridCell* GridCell;unsigned char Other[16];CEngineInternalPrimitiveBase* NextPrimitive;void* RefPrimitive;CEngineInternalPrimitiveBase* NextLayerMask;void* RefLayerMask;};
#else
#define FABLE_RETAIL_SCENEGRID_VISIBILITY_PASS27
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_NEXT_PASS23
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/CEngineInternalPrimitiveOcclusionBase.h"
#include "engine/CEnginePersistentPrimitiveBase.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CEnginePrimitiveOcclusionManager.h"
#include "engine/CEngineInternalPrimitiveOcclusionGroup.h"
#endif
class CEnginePrimitiveHandle;
struct CPersistentPrimitiveMethods {virtual ~CPersistentPrimitiveMethods();virtual void Delete()const;virtual void ReservedSlot2();virtual void NotifyReleased(const CEnginePrimitiveHandle&);long IVRefCount;long Type;};
template<class T> class CIVCountedPointer { public:T* m_p;
 long GetRefCount()const{return m_p?m_p->IVRefCount:0;}
 T* operator->()const{return m_p;}
 void Release(){T* p=m_p;if(p){if(--p->IVRefCount==0)p->Delete();m_p=0;}}
 CIVCountedPointer& operator=(T* p){Release();m_p=p;return *this;}
};
class CEnginePrimitiveHandle { public:void* VTable;CIVCountedPointer<CPersistentPrimitiveMethods> Data;
 FABLE_FORCEINLINE void Clear(){if(Data.GetRefCount()==1)Data->NotifyReleased(*this);Data=0;}
};
class CEnginePrimitiveOcclusionInfo;
struct CNativeOcclusionBase {CEngineInternalPrimitiveBase Base;CEnginePrimitiveOcclusionInfo* OcclusionInfo[2];};
struct CPrimitiveVirtuals {
 virtual void s00();virtual void s01();virtual void s02();virtual void s03();virtual void s04();virtual void s05();virtual void s06();virtual void s07();virtual void s08();virtual void s09();virtual void s10();virtual void s11();virtual void s12();virtual void s13();virtual void s14();virtual void s15();virtual void s16();virtual void s17();virtual void s18();virtual void s19();virtual void s20();virtual void s21();virtual void s22();virtual void s23();virtual void s24();virtual void s25();virtual void s26();virtual CNativeOcclusionBase* GetAsOcclusionPrimitive();
};
#ifndef _MSC_VER
class CEnginePrimitiveOcclusionManager { public:unsigned char Header[12];unsigned long PrimitiveOccludeDelay;};
#endif
// NF53: GetOccludedFrames is the shared header's (?GetOccludedFrames@CEnginePrimitiveOcclusionManager@@QAEJAAVCEnginePrimitiveOcclusionInfo@@@Z 0x00B2FAC0,
//   FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER_OCCLUDED + _SET), was the view's own pointer-taking declaration.
struct CEnginePrimitiveOcclusionManagerMethods:CEnginePrimitiveOcclusionManager {
 FABLE_FORCEINLINE bool IsVisible(CEnginePrimitiveOcclusionInfo* info){if(IsPrimitiveOccluded(*info))return false;return true;}   // FableWin.pdb inline IsPrimitiveOccluded
};
namespace NEngineInternal { extern CEnginePrimitiveOcclusionManager* GPPrimitiveOcclusionManager; }   // 0x01436E58 ?GPPrimitiveOcclusionManager@NEngineInternal@@3PAVCEnginePrimitiveOcclusionManager@@A (Ego_r.pdb + FableWin.pdb)
// The row's CEnginePrimitiveOcclusionManagerMethods view (extra member declarations, no data) is reached by a static_cast of the PDB-typed pointer.
class CEngineSceneGridCell { public:CEngineSceneGridCell* Parent;CEngineInternalPrimitiveBase* FirstPrimitive;float BoundingBox[6],DrawDistance;CEnginePrimitiveHandle GroupPrimitiveHandle[2];long LocalCount;unsigned long TotalCount,RenderMask,OccludedLayers;unsigned char Flags,OccludedFrames,PreloadFrames;private: void DeleteOcclusionGroup(EEngineOcclusionLayer layer,bool reset); public:private:bool CheckVisibilityResults(EEngineOcclusionLayer layer,unsigned long,unsigned long,bool force);public:};
struct CNativeOcclusionGroup {CNativeOcclusionBase Base;CEngineSceneGridCell* GridCell;void* Grid;unsigned long GridX,GridY,FramesRendered;};
static FABLE_FORCEINLINE bool IsLayerVisible(CNativeOcclusionBase* p,long layer){if(layer!=-1){CEnginePrimitiveOcclusionInfo* info=p->OcclusionInfo[layer];if(info && static_cast<CEnginePrimitiveOcclusionManagerMethods*>(NEngineInternal::GPPrimitiveOcclusionManager)->IsVisible(info))return true;}return false;}
bool CEngineSceneGridCell::CheckVisibilityResults(EEngineOcclusionLayer layer,unsigned long,unsigned long,bool force){
 bool visible=false;
 for(CEngineInternalPrimitiveBase* p=FirstPrimitive;p;){
  CEngineInternalPrimitiveBase* next=p->GetNextPrimitive();
  CNativeOcclusionBase* occ=reinterpret_cast<CPrimitiveVirtuals*>(p)->GetAsOcclusionPrimitive();
  if(occ && (force || (occ->Base.EnginePrimitiveFlags&0x4000) || IsLayerVisible(occ,layer))){
   visible=true;OccludedFrames=0;
   if(reinterpret_cast<CPersistentPrimitiveMethods*>(p)->Type==0x29){
    CNativeOcclusionGroup* group=reinterpret_cast<CNativeOcclusionGroup*>(p);CEngineSceneGridCell* cell=group->GridCell;
    reinterpret_cast<CEngineInternalPrimitiveBase*>(p)->RemoveFromList();cell->DeleteOcclusionGroup(layer,group->FramesRendered>1);
   }
  }
  p=next;
 }
 if(visible)return true;
 ++OccludedFrames;return false;
}