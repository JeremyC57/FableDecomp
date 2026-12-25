// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONSTATICMESH
#ifndef FABLE_ENGINE_CENGINECLOTHSIMULATIONSTATICMESH_H
#define FABLE_ENGINE_CENGINECLOTHSIMULATIONSTATICMESH_H
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33
#define FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33
#endif
#include "engine/CEngineClothSimulationMeshBase.h"
class C3DMeshInfo;
class CEngineInternalPrimitiveStaticMesh;
class CEngineClothSimulationStaticMesh : public CEngineClothSimulationMeshBase {
public:
    CEngineClothSimulationStaticMesh(const C3DMeshInfo* meshInfo, unsigned long primitiveIndex, CEngineInternalPrimitiveStaticMesh* owner);
    virtual void RunSimulation();                                                                                            // slot 6 0x00B81F30
protected:
    virtual bool CalcAndSetRunState();                                                                                       // slot 8 0x00B81180
    // the destructor is implicit (compiler-made in the PDBs)
};
#endif
#endif
