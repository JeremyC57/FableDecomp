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
#ifdef FABLE_RETAIL_CENGINECLOTHSIMULATIONSTATICMESH_RENDER
class C3DPrimitive2;
class CEngineSubPrimitiveStaticMesh;
enum ERenderPassType;
#endif
class CEngineClothSimulationStaticMesh : public CEngineClothSimulationMeshBase {
public:
    CEngineClothSimulationStaticMesh(const C3DMeshInfo* meshInfo, unsigned long primitiveIndex, CEngineInternalPrimitiveStaticMesh* owner);
    virtual void RunSimulation();                                                                                            // slot 6 0x00B81F30
#ifdef FABLE_RETAIL_CENGINECLOTHSIMULATIONSTATICMESH_RENDER
    // Opt-in (kit C_NHEAD_3, row 0x00B812F0): ?Render@CEngineClothSimulationStaticMesh@@QAEXABVC3DPrimitive2@@ABVCEngineSubPrimitiveStaticMesh@@W4ERenderPassType@@@Z
    // (both PDBs; public, not virtual). Declaration only.
    void Render(const C3DPrimitive2& primitive, const CEngineSubPrimitiveStaticMesh& sub_primitive, ERenderPassType pass_type);   // 0x00B812F0
#endif
protected:
    virtual bool CalcAndSetRunState();                                                                                       // slot 8 0x00B81180
    // the destructor is implicit (compiler-made in the PDBs)
};
#endif
#endif
