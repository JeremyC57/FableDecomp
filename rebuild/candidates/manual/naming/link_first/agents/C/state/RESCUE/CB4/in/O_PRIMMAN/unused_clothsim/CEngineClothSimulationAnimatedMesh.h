#ifndef FABLE_ENGINE_CENGINECLOTHSIMULATIONANIMATEDMESH_H
#define FABLE_ENGINE_CENGINECLOTHSIMULATIONANIMATEDMESH_H
// CEngineClothSimulationAnimatedMesh: RTTI .?AVCEngineClothSimulationAnimatedMesh@@ : CEngineClothSimulationMeshBase; class table 0x012A39C0 (10 slots), sizeof 0xB4 (no members of its own).
// Functions with their access from Ego_r.pdb and FableWin.pdb. Both PDBs name the destructor UAE; it is written by the compiler, so it is not declared.
#include "engine/CEngineClothSimulationMeshBase.h"
class C3DPrimitive2;
class C3DMesh2;
class C3DAnimationBlendState;
class CEngineInternalPrimitiveAnimatedMesh;
#include "engine/CEngineRenderEnums.h"
class CEngineSubPrimitiveAnimatedMesh;
class CEngineClothSimulationAnimatedMesh : public CEngineClothSimulationMeshBase {
public:
    CEngineClothSimulationAnimatedMesh(const C3DMeshInfo* mesh_info, unsigned long primitive_index, CEngineInternalPrimitiveAnimatedMesh* owner);   // 0x00B81ED0
    virtual void RunSimulation();                                        // slot 6  0x00B82100
    virtual void Render(const C3DPrimitive2&, const CEngineSubPrimitiveAnimatedMesh&, const C3DMesh2&, const C3DAnimationBlendState&,
        const C3DAnimationBlendState&, float, const CMatrix3x4&, ERenderPassType);   // slot 9  0x00B814B0
protected:
    virtual bool CalcAndSetRunState();                                   // slot 8  0x00B81230
};
FABLE_STATIC_ASSERT(sizeof(CEngineClothSimulationAnimatedMesh) == 0xB4);
#endif
