// CEngineInternalPrimitive2DAnimatedMesh::InitialiseSimulation(const C3DMeshInfo*, const C3DMesh2&) -- build the cloth simulations of the mesh once and register them with the simulation manager
// Leaf: ?InitialiseSimulation@CEngineInternalPrimitive2DAnimatedMesh@@UAEXPBVC3DMeshInfo@@ABVC3DMesh2@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCFDE0, `ret 8`.
// Identity: slot 34 of CEngineInternalPrimitive2DAnimatedMesh's vftable 0x012A7A44, inherited by CEngineInternalPrimitive2DMorphedAnimatedMesh's; the spelling is in
//   Ego_r.pdb and FableWin.pdb.
// Callees: CEnginePrimitiveSimulationInfo() 0x00B81E00, CEngineClothSimulation2DAnimatedMesh(...) 0x00B81F00, CCountedPointer<CEngineSimulationBase>(T*) 0x00BA7CF0,
//   CEnginePrimitiveSimulationInfo::AddSimulation 0x00B82330, CEngineSimulationManager::AddSimulationInfo 0x00B817D0.
// Classes: all from the shared headers. SimulationInfo +0x64 (engine/CEngineInternalPrimitiveMeshBase.h).
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DANIMATEDMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_C3DPRIMITIVE2_CLOTHPRIMITIVES
#define FABLE_RETAIL_C3DMESH2_PRIMITIVES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT                   // Reset stores the new object without AddRef
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR                      // 0x00BA7CF0 is called
#define FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_CTOR_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_ADDSIMULATION
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_ADDSIMULATIONINFO
#define FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33
#define FABLE_RETAIL_VT_CENGINECLOTHSIMULATION2DANIMATEDMESH
#include "engine/CEngineInternalPrimitive2DAnimatedMesh.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CEnginePrimitiveSimulationInfo.h"
#include "engine/CEngineSimulationManager.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DMesh2.h"
#include "engine/CEngineClothSimulation2DAnimatedMesh.h"

namespace NEngineInternal { extern CEngineSimulationManager* GPSimulationManager; }   // 0x01436E68

void CEngineInternalPrimitive2DAnimatedMesh::InitialiseSimulation(const C3DMeshInfo* info, const C3DMesh2& mesh)
{
    if (SimulationInfo.IsNull()) {
        SimulationInfo.Reset(new CEnginePrimitiveSimulationInfo);
        for (unsigned long i = 0; i < mesh.GetPrimitiveCount(); ++i) {
            if (!mesh.GetPrimitive(i)->ClothPrimitives.empty()) {
                CCountedPointer<CEngineSimulationBase> simulation(new CEngineClothSimulation2DAnimatedMesh(info, i, this));
                SimulationInfo->AddSimulation(i, simulation);
            }
        }
        NEngineInternal::GPSimulationManager->AddSimulationInfo(SimulationInfo, true, true);
    }
}
