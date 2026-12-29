// CEngineInternalPrimitiveStaticMesh::InitialiseSimulation(const C3DMeshInfo*, const C3DMesh2&) -- build the cloth simulations of the mesh once and register them with the simulation manager
// Leaf: ?InitialiseSimulation@CEngineInternalPrimitiveStaticMesh@@QAEXPBVC3DMeshInfo@@ABVC3DMesh2@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B9DE90, `ret 8`.
// Callees: CEnginePrimitiveSimulationInfo() 0x00B81E00, CEngineClothSimulationStaticMesh(...) 0x00B81EA0, CCountedPointer<CEngineSimulationBase>(T*) 0x00BA7CF0,
//   CEnginePrimitiveSimulationInfo::AddSimulation 0x00B82330, CEngineSimulationManager::AddSimulationInfo 0x00B817D0.
// Classes: all from the shared headers. SimulationInfo +0x64, BulletTimeAffectsCloth +0x60 (engine/CEngineInternalPrimitiveMeshBase.h).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_C3DPRIMITIVE2_CLOTHPRIMITIVES
#define FABLE_RETAIL_C3DMESH2_PRIMITIVES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT                   // Reset stores the new object without AddRef
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR                      // 0x00BA7CF0 is called
#define FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_CTOR_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_ADDSIMULATION
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_ADDSIMULATIONINFO
#define FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33
#define FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONSTATICMESH
#include "engine/CEngineInternalPrimitiveStaticMesh.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CEnginePrimitiveSimulationInfo.h"
#include "engine/CEngineSimulationManager.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DMesh2.h"
#include "engine/CEngineClothSimulationStaticMesh.h"

namespace NEngineInternal { extern CEngineSimulationManager* GPSimulationManager; }   // 0x01436E68

void CEngineInternalPrimitiveStaticMesh::InitialiseSimulation(const C3DMeshInfo* info, const C3DMesh2& mesh)
{
    if (SimulationInfo.IsNull()) {
        SimulationInfo.Reset(new CEnginePrimitiveSimulationInfo);
        for (unsigned long i = 0; i < mesh.GetPrimitiveCount(); ++i) {
            if (!mesh.GetPrimitive(i)->ClothPrimitives.empty()) {
                CCountedPointer<CEngineSimulationBase> simulation(new CEngineClothSimulationStaticMesh(info, i, this));
                SimulationInfo->AddSimulation(i, simulation);
            }
        }
        NEngineInternal::GPSimulationManager->AddSimulationInfo(SimulationInfo, false, BulletTimeAffectsCloth);
    }
}
