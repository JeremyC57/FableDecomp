// CEngineInternalPrimitive2DAnimatedMesh::InitialiseSimulation(const C3DMeshInfo*,const C3DMesh2&) -- build cloth simulation once and register it
// Leaf: ?InitialiseSimulation@CEngineInternalPrimitive2DAnimatedMesh@@UAEXPBVC3DMeshInfo@@ABVC3DMesh2@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCFDE0.
// Identity: slot 34 of CEngineInternalPrimitive2DAnimatedMesh's vftable 0x012A7A44, inherited by CEngineInternalPrimitive2DMorphedAnimatedMesh's; the spelling is in
//   Ego_r.pdb and FableWin.pdb. The mesh class is the shared header's; the simulation-info pointer at +0x64 is read through the row's SimulationInfoPointer
//   view and the other local models stay, as in the 3D twin 0x00BCFCB0.
// Native C3DPrimitive2 strideA0 vs donorAC (three arrays each shrink4); cloth array begins20 in both; primitive array count90/pointer94 vs donor98/9C.
// SimulationInfo is native20 vs donor24, cloth simulation180 vs184 (ParticleSims12 vs16).
// Callees: B81E00 info ctor, B81F00 animated cloth ctor (it takes the AnimatedMesh base), BA7CF0 counted pointer ctor, B82330 add, B817D0 register.
// BA7CF0 creates12-byte block(count0,destroy4,object8), destroyBA7990 is actual one-argument fastcall wrapper.
#include <stddef.h>
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DANIMATEDMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#include "fable_compiler.h"
#include "engine/CEngineInternalPrimitive2DAnimatedMesh.h"
#include "engine/CIVCountedPointeeBase.h"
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
struct CEngineClothSimulation2DAnimatedMesh:CEngineSimulationBase {
 SimulationArray ParticleSims;ClothMatrix CurrentTransform,LastTransform,InverseTransform;const C3DMeshInfo* MeshInfo;unsigned int PrimitiveIndex;CEngineInternalPrimitiveAnimatedMesh* Owner;
 CEngineClothSimulation2DAnimatedMesh(const C3DMeshInfo*,unsigned long,CEngineInternalPrimitiveAnimatedMesh*); //00B81F00
};
static FABLE_FORCEINLINE SimulationInfoPointer& Simulation(CEngineInternalPrimitiveAnimatedMesh* mesh){return *reinterpret_cast<SimulationInfoPointer*>(reinterpret_cast<char*>(mesh)+0x64);}
#ifdef _MSC_VER
FABLE_STATIC_ASSERT(sizeof(CEnginePrimitiveSimulationInfo)==20);
FABLE_STATIC_ASSERT(sizeof(CEngineClothSimulation2DAnimatedMesh)==180);
FABLE_STATIC_ASSERT(sizeof(C3DPrimitive2)==0xa0);
#endif
void CEngineInternalPrimitive2DAnimatedMesh::InitialiseSimulation(const C3DMeshInfo* info,const C3DMesh2& mesh){
 if(!Simulation(this).Data){
  Simulation(this).Set(new CEnginePrimitiveSimulationInfo);
  for(unsigned int i=0;i<mesh.PrimitiveCount;++i){
   if(!mesh.Primitives[i].ClothPrimitives.Empty()){
    SimulationPointer simulation(new CEngineClothSimulation2DAnimatedMesh(info,i,this));Simulation(this).Data->AddSimulation(i,simulation);
   }
  }
  g_SimulationManager->AddSimulationInfo(Simulation(this),true,true);
 }
}