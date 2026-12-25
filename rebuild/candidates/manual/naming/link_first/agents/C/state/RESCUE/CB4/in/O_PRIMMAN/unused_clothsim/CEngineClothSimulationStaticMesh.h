#ifndef FABLE_ENGINE_CENGINECLOTHSIMULATIONSTATICMESH_H
#define FABLE_ENGINE_CENGINECLOTHSIMULATIONSTATICMESH_H
// CEngineClothSimulationStaticMesh: RTTI .?AVCEngineClothSimulationStaticMesh@@ : CEngineClothSimulationMeshBase; class table 0x012A3998 (9 slots), sizeof 0xB4 (no members of its own).
// Functions with their access from Ego_r.pdb and FableWin.pdb. Both PDBs name the destructor UAE; it is written by the compiler, so it is not declared.
#include "engine/CEngineClothSimulationMeshBase.h"
class C3DPrimitive2;
class C3DMesh2;
class C3DAnimationBlendState;
class CEngineInternalPrimitiveStaticMesh;
class CEngineClothSimulationStaticMesh : public CEngineClothSimulationMeshBase {
public:
    CEngineClothSimulationStaticMesh(const C3DMeshInfo* mesh_info, unsigned long primitive_index, CEngineInternalPrimitiveStaticMesh* owner);   // 0x00B81EA0
    virtual void RunSimulation();                                        // slot 6  0x00B81F30
protected:
    virtual bool CalcAndSetRunState();                                   // slot 8  0x00B81180
};
FABLE_STATIC_ASSERT(sizeof(CEngineClothSimulationStaticMesh) == 0xB4);
#endif
