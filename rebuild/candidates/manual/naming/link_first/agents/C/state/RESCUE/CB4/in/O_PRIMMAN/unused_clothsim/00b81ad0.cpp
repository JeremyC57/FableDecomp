// CEngineClothSimulationMeshBase::CEngineClothSimulationMeshBase(C3DMeshInfo*, unsigned long, CEngineInternalPrimitiveMeshBase*) -- constructor: CEngineSimulationBase (reference count 1, the next simulation id), an empty ParticleSims vector, the mesh/index/owner arguments, and the three transforms set to identity
// Leaf: ??0CEngineClothSimulationMeshBase@@QAE@PBVC3DMeshInfo@@KPAVCEngineInternalPrimitiveMeshBase@@@Z
// Naming (NF538, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ??0CEngineClothSimulationMeshBase@@QAE@PBVC3DMeshInfo@@KPAVCEngineInternalPrimitiveMeshBase@@@Z
//   (a const C3DMeshInfo*), the spelling the landed 0x00B81EA0 binds here; engine/CEngineClothSimulationMeshBase.h declares
//   `CEngineClothSimulationMeshBase(const C3DMeshInfo*, unsigned long, CEngineInternalPrimitiveMeshBase*);` (mangles to the new self).
//   The MeshInfo member becomes const C3DMeshInfo*, as engine/CEngineClothSimulationMeshBase.h declares it (+0xA8; offset unchanged). Was ...QAE@PAVC3DMeshInfo@@KPAV...@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B81AD0, 236 bytes (+ int3 padding), `ret 0Ch`.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0. Vtables: 0x012A38FC CEngineSimulationBase (stored by its
//   inline ctor, as landed 0x00B80900), 0x012A3924 CEngineClothSimulationMeshBase (RTTI). Global: the simulation manager
//   0x01436E68 (NextSimStepOffset +0x1c).
// Layout: engine/CEngineClothSimulationMeshBase.h.
// Shape: the vector is empty; the three arguments go into the initialiser list; the matrices are set to identity in the body
//   (Current, Inverse, Last: retail's store order).
// Unit: the simulation classes stand in this one file, as in the original: 0x00B80900, 0x00B81AD0, 0x00B81E60, 0x00B81EA0, 0x00B81ED0, 0x00B81F00.
//   The rows of the others, and of the deleting destructors, include this file (Option S).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH
#define FABLE_RETAIL_CENGINESIMULATIONBASE_CTOR
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETNEXTSIMSTEPOFFSET
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMATRIX3X4_SETIDENTITY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineSimulationManager.h"
#include "engine/CEngineClothSimulationStaticMesh.h"
#include "engine/CEngineClothSimulation2DAnimatedMesh.h"
#include "engine/CEngineInternalPrimitiveStaticMesh.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"

namespace NEngineInternal { extern CEngineSimulationManager* GPSimulationManager; }   // 0x01436E68, Ego_d.pdb

CEngineSimulationBase::CEngineSimulationBase()                          // 0x00B80900
    : RunState(RUNSTATE_STOPPED), SimStepOffset(NEngineInternal::GPSimulationManager->GetNextSimStepOffset())
{
}

CEngineClothSimulationMeshBase::CEngineClothSimulationMeshBase(const C3DMeshInfo* mesh_info, unsigned long primitive_index, CEngineInternalPrimitiveMeshBase* owner)
    : MeshInfo(mesh_info), PrimitiveIndex(primitive_index), Owner(owner)
{
    CurrentTransform.SetIdentity();
    InverseTransform.SetIdentity();
    LastTransform.SetIdentity();
}

CEngineClothSimulationMeshBase::~CEngineClothSimulationMeshBase()       // 0x00B81E60
{
    ClearParticleSims();
}

CEngineClothSimulationStaticMesh::CEngineClothSimulationStaticMesh(const C3DMeshInfo* mesh_info, unsigned long primitive_index, CEngineInternalPrimitiveStaticMesh* owner)
    : CEngineClothSimulationMeshBase(mesh_info, primitive_index, owner)   // 0x00B81EA0
{
}

CEngineClothSimulationAnimatedMesh::CEngineClothSimulationAnimatedMesh(const C3DMeshInfo* mesh_info, unsigned long primitive_index, CEngineInternalPrimitiveAnimatedMesh* owner)
    : CEngineClothSimulationMeshBase(mesh_info, primitive_index, owner)   // 0x00B81ED0
{
}

CEngineClothSimulation2DAnimatedMesh::CEngineClothSimulation2DAnimatedMesh(const C3DMeshInfo* mesh_info, unsigned long primitive_index, CEngineInternalPrimitiveAnimatedMesh* owner)
    : CEngineClothSimulationAnimatedMesh(mesh_info, primitive_index, owner)   // 0x00B81F00
{
}
