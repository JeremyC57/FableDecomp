// CEngineInternalPrimitiveAnimatedMesh::InitialiseSimulation(const C3DMeshInfo*, const C3DMesh2&) -- build the cloth simulations of the mesh once and register them with the simulation manager
// Leaf: ?InitialiseSimulation@CEngineInternalPrimitiveAnimatedMesh@@UAEXPBVC3DMeshInfo@@ABVC3DMesh2@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCFCB0, `ret 8`.
// Identity (P4A_E3C): slot 34 of CEngineInternalPrimitiveAnimatedMesh's vftable 0x012A79B4 (and of the derived FromFile vftable 0x012A7B74), in the
//   Ego_r.pdb and FableWin.pdb name sets.
// Callees: CEnginePrimitiveSimulationInfo() 0x00B81E00, CEngineClothSimulationAnimatedMesh(...) 0x00B81ED0, CCountedPointer<CEngineSimulationBase>(T*) 0x00BA7CF0,
//   CEnginePrimitiveSimulationInfo::AddSimulation 0x00B82330, CEngineSimulationManager::AddSimulationInfo 0x00B817D0.
// Classes: all from the shared headers. SimulationInfo +0x64 (engine/CEngineInternalPrimitiveMeshBase.h).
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
#define FABLE_RETAIL_C3DPRIMITIVE2_CLOTHPRIMITIVES
#define FABLE_RETAIL_C3DMESH2_PRIMITIVES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT                   // Reset stores the new object without AddRef
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR                      // 0x00BA7CF0 is called
#define FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_CTOR_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_ADDSIMULATION
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_ADDSIMULATIONINFO
#define FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33
#define FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONANIMATEDMESH
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CEnginePrimitiveSimulationInfo.h"
#include "engine/CEngineSimulationManager.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DMesh2.h"
#include "engine/CEngineClothSimulationAnimatedMesh.h"

namespace NEngineInternal { extern CEngineSimulationManager* GPSimulationManager; }   // 0x01436E68

void CEngineInternalPrimitiveAnimatedMesh::InitialiseSimulation(const C3DMeshInfo* info, const C3DMesh2& mesh)
{
    if (SimulationInfo.IsNull()) {
        SimulationInfo.Reset(new CEnginePrimitiveSimulationInfo);
        for (unsigned long i = 0; i < mesh.GetPrimitiveCount(); ++i) {
            if (!mesh.GetPrimitive(i)->ClothPrimitives.empty()) {
                CCountedPointer<CEngineSimulationBase> simulation(new CEngineClothSimulationAnimatedMesh(info, i, this));
                SimulationInfo->AddSimulation(i, simulation);
            }
        }
        NEngineInternal::GPSimulationManager->AddSimulationInfo(SimulationInfo, false, false);
    }
}
