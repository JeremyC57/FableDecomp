// CEngineClothSimulationMeshBase::CEngineClothSimulationMeshBase(const C3DMeshInfo*, unsigned long, CEngineInternalPrimitiveMeshBase*) -- constructor: CEngineSimulationBase (stopped, the next step offset), an empty ParticleSims array, the three arguments, and three identity matrices
// Leaf: ??0CEngineClothSimulationMeshBase@@QAE@PBVC3DMeshInfo@@KPAVCEngineInternalPrimitiveMeshBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B81AD0, 236 bytes (+ int3 padding), `ret 0Ch`.
// Unit: this file holds the constructors and the destructor of the cloth simulation classes. Both PDBs have all of them in Engine_Simulation_Manager.obj.
//   Written here: 0x00B80900, 0x00B81AD0, 0x00B81E60, 0x00B81EA0, 0x00B81ED0, 0x00B81F00. Made by the compiler from the class texts: the deleting destructors
//   0x00B829D0, 0x00B84120, 0x00B84170, 0x00B84190, 0x00B841E0, ~CEngineClothSimulationAnimatedMesh 0x00B84030 and CParticleContext::CParticleContext 0x00B80660. Their rows include this file.
// Names: the PDB spellings (Ego_r.pdb, FableWin.pdb). The global 0x01436E68 has its name from Ego_d.pdb alone: ?GPSimulationManager@NEngineInternal@@3PAVCEngineSimulationManager@@A.
//   GetNextSimStepOffset() is a public member in both PDBs and has no body of its own in Fable.exe.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0. Tables: CEngineSimulationBase 0x012A38FC (its constructor is expanded), CEngineClothSimulationMeshBase 0x012A3924.
// Layout: engine/CEngineClothSimulationMeshBase.h. Retail's array has 12 bytes for the 16 of Ego_r, so the members after it stand 4 bytes lower.
// Shape: the matrices are set in the body in the order Current, Inverse, Last, as retail stores them.
#define FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONSTATICMESH
#define FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONANIMATEDMESH
#define FABLE_RETAIL_VT_CENGINECLOTHSIMULATION2DANIMATEDMESH
#define FABLE_RETAIL_CPARTICLECONTEXT_CTOR_BODY
#define FABLE_RETAIL_CENGINESIMULATIONBASE_CTOR
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETNEXTSIMSTEPOFFSET
#define FABLE_RETAIL_CMATRIX3X4_SETIDENTITY           // CMatrix3x4::SetIdentity, expanded three times in 0x00B81AD0
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL        // std::__destroy_aux 0x00B833F0 is __fastcall
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_SIZE128
#include "engine/CEngineInternalPrimitiveStaticMesh.h"       // the owner of each class, a CEngineInternalPrimitiveMeshBase
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/CEngineClothSimulationStaticMesh.h"
#include "engine/CEngineClothSimulation2DAnimatedMesh.h"
#include "engine/CEngineSimulationManager.h"
namespace NEngineInternal { extern CEngineSimulationManager* GPSimulationManager; }   // 0x01436E68

// 0x00B80900
CEngineSimulationBase::CEngineSimulationBase()
    : RunState(RUNSTATE_STOPPED), SimStepOffset(NEngineInternal::GPSimulationManager->GetNextSimStepOffset())
{
}

// 0x00B81AD0
CEngineClothSimulationMeshBase::CEngineClothSimulationMeshBase(const C3DMeshInfo* meshInfo, unsigned long primitiveIndex, CEngineInternalPrimitiveMeshBase* owner)
    : MeshInfo(meshInfo), PrimitiveIndex(primitiveIndex), Owner(owner)
{
    CurrentTransform.SetIdentity();
    InverseTransform.SetIdentity();
    LastTransform.SetIdentity();
}

// 0x00B81E60; expanded in the deleting destructors 0x00B84120 and 0x00B84190 and in 0x00B84030
CEngineClothSimulationMeshBase::~CEngineClothSimulationMeshBase()
{
    ClearParticleSims();
}

// 0x00B81EA0
CEngineClothSimulationStaticMesh::CEngineClothSimulationStaticMesh(const C3DMeshInfo* meshInfo, unsigned long primitiveIndex, CEngineInternalPrimitiveStaticMesh* owner)
    : CEngineClothSimulationMeshBase(meshInfo, primitiveIndex, owner)
{
}

// 0x00B81ED0
CEngineClothSimulationAnimatedMesh::CEngineClothSimulationAnimatedMesh(const C3DMeshInfo* meshInfo, unsigned long primitiveIndex, CEngineInternalPrimitiveAnimatedMesh* owner)
    : CEngineClothSimulationMeshBase(meshInfo, primitiveIndex, owner)
{
}

// 0x00B81F00
CEngineClothSimulation2DAnimatedMesh::CEngineClothSimulation2DAnimatedMesh(const C3DMeshInfo* meshInfo, unsigned long primitiveIndex, CEngineInternalPrimitiveAnimatedMesh* owner)
    : CEngineClothSimulationAnimatedMesh(meshInfo, primitiveIndex, owner)
{
}
