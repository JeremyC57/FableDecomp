// CEngineInternalPrimitiveAnimatedMesh::InitialiseSimulation(const C3DMeshInfo*,const C3DMesh2&) -- build cloth simulation once and register it
// Actual headers retained. Mesh owner SimulationInfo at64 is opaque in donor; native primitive array count90/pointer94 vs donor98/9C.
// Native C3DPrimitive2 strideA0 vs donorAC (three arrays each shrink4); cloth array begins20 in both.
// SimulationInfo is native20 vs donor24, cloth simulation180 vs184 (ParticleSims12 vs16).
// Callees: B81E00 info ctor, B81ED0 animated cloth ctor, BA7CF0 counted pointer ctor, B82330 add, B817D0 register.
// BA7CF0 creates12-byte block(count0,destroy4,object8), destroyBA7990 is actual one-argument fastcall wrapper.
// Leaf: ?InitialiseSimulation@CEngineInternalPrimitiveAnimatedMesh@@UAEXPBVC3DMeshInfo@@ABVC3DMesh2@@@Z
// Identity (P4A_E3C): self ?InitialiseSimulation@CEngineInternalPrimitiveAnimatedMesh@@UAEXPBVC3DMeshInfo@@ABVC3DMesh2@@@Z, slot 34 of
//   CEngineInternalPrimitiveAnimatedMesh's vftable 0x012A79B4 (and of the derived FromFile vftable 0x012A7B74), in the Ego_r.pdb and FableWin.pdb
//   name sets; declared by the shared engine/CEngineInternalPrimitiveAnimatedMesh.h. Was the row-local
//   ?InitialiseSimulation@CEngineInternalPrimitiveAnimatedMesh_Methods@@QAEXPBVC3DMeshInfo@@ABVC3DMesh2@@@Z on the quarantined flat header;
//   the simulation-info pointer at +0x64 is read through the row's SimulationInfoPointer view, the other local models stay.
#include <stddef.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEBUG_BONE_PASS29
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_ANIMATED_MESH_WORLD_BOUNDS_PASS32
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETCENTERDIAG
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_SUMS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_SILHOUETTES
#include "engine/CMatrix3x4.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/C3DMeshInfo.h"
#include "engine/CEngineSimulationManager.h"
class CEngineSimulationBase;
struct SimulationCountInfo {int References;void(__fastcall* Destroy)(CEngineSimulationBase*);CEngineSimulationBase* Object;};
struct SimulationPointer {
 CEngineSimulationBase* Data;SimulationCountInfo* Info;
 SimulationPointer(CEngineSimulationBase*); //00BA7CF0
 ~SimulationPointer(){if(Info){--Info->References;if(Info->References==0){Info->Destroy(Info->Object);delete Info;}}Data=0;Info=0;}
};
struct SimulationArray {SimulationPointer* Start;SimulationPointer* Finish;SimulationPointer* Limit;bool Empty()const{return Start==Finish;}};
// Native CIVCountedPointer pointee: actual unsigned IVRefCount and const Delete slot1 (0042D930).
class CEnginePrimitiveSimulationInfo:public CIVCountedPointeeBase { public:
 SimulationArray Simulations;
 CEnginePrimitiveSimulationInfo(); //00B81E00
 void AddSimulation(unsigned int,const SimulationPointer&); //00B82330
 void Release(){if(--IVRefCount==0)Delete();}   // CIVCountedPointeeBase::Delete, slot 1 (0x0042D930), as a virtual call
};
struct SimulationInfoPointer {
 CEnginePrimitiveSimulationInfo* Data;
 void Set(CEnginePrimitiveSimulationInfo* p){if(Data){Data->Release();Data=0;}Data=p;}
};
struct CEngineSimulationManager_Methods:CEngineSimulationManager {void AddSimulationInfo(const SimulationInfoPointer&,bool,bool);}; //00B817D0
extern CEngineSimulationManager_Methods* g_SimulationManager; //01436E68
class C3DPrimitive2 { public:unsigned char Prefix[0x20];SimulationArray ClothPrimitives;unsigned char Tail[0xa0-0x2c];};
class C3DMesh2 { public:unsigned char Prefix[0x90];unsigned int PrimitiveCount;C3DPrimitive2* Primitives;};
class CEngineSimulationBase { public:void* VTable;int RunState;unsigned char SimStepOffset;unsigned char Align[3];};
struct ClothVector {float X,Y,Z;};struct ClothMatrix {ClothVector X,Y,Z,Position;};
struct CEngineClothSimulationAnimatedMesh:CEngineSimulationBase {
 SimulationArray ParticleSims;ClothMatrix CurrentTransform,LastTransform,InverseTransform;const C3DMeshInfo* MeshInfo;unsigned int PrimitiveIndex;CEngineInternalPrimitiveAnimatedMesh* Owner;
 CEngineClothSimulationAnimatedMesh(const C3DMeshInfo*,unsigned long,CEngineInternalPrimitiveAnimatedMesh*); //00B81ED0
};
static FABLE_FORCEINLINE SimulationInfoPointer& Simulation(CEngineInternalPrimitiveAnimatedMesh* mesh){return *reinterpret_cast<SimulationInfoPointer*>(reinterpret_cast<char*>(mesh)+0x64);}
#ifdef _MSC_VER
FABLE_STATIC_ASSERT(sizeof(CEnginePrimitiveSimulationInfo)==20);
FABLE_STATIC_ASSERT(sizeof(CEngineClothSimulationAnimatedMesh)==180);
FABLE_STATIC_ASSERT(sizeof(C3DPrimitive2)==0xa0);
#endif
void CEngineInternalPrimitiveAnimatedMesh::InitialiseSimulation(const C3DMeshInfo* info,const C3DMesh2& mesh){
 if(!Simulation(this).Data){
  Simulation(this).Set(new CEnginePrimitiveSimulationInfo);
  for(unsigned int i=0;i<mesh.PrimitiveCount;++i){
   if(!mesh.Primitives[i].ClothPrimitives.Empty()){
    SimulationPointer simulation(new CEngineClothSimulationAnimatedMesh(info,i,this));Simulation(this).Data->AddSimulation(i,simulation);
   }
  }
  g_SimulationManager->AddSimulationInfo(Simulation(this),false,false);
 }
}