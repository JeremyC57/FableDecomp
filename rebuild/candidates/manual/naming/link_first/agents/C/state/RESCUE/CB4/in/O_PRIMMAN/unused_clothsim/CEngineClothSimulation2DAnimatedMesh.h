#ifndef FABLE_ENGINE_CENGINECLOTHSIMULATION2DANIMATEDMESH_H
#define FABLE_ENGINE_CENGINECLOTHSIMULATION2DANIMATEDMESH_H
// CEngineClothSimulation2DAnimatedMesh: RTTI .?AVCEngineClothSimulation2DAnimatedMesh@@ : CEngineClothSimulationAnimatedMesh; class table 0x012A39EC (10 slots), sizeof 0xB4 (no members of its own).
// Functions with their access from Ego_r.pdb and FableWin.pdb. Both PDBs name the destructor UAE; it is written by the compiler, so it is not declared.
#include "engine/CEngineClothSimulationAnimatedMesh.h"
class C3DPrimitive2;
class C3DMesh2;
class C3DAnimationBlendState;
class CEngineInternalPrimitiveAnimatedMesh;
class CEngineClothSimulation2DAnimatedMesh : public CEngineClothSimulationAnimatedMesh {
public:
    CEngineClothSimulation2DAnimatedMesh(const C3DMeshInfo* mesh_info, unsigned long primitive_index, CEngineInternalPrimitiveAnimatedMesh* owner);   // 0x00B81F00
    virtual void Render(const C3DPrimitive2&, const CEngineSubPrimitiveAnimatedMesh&, const C3DMesh2&, const C3DAnimationBlendState&,
        const C3DAnimationBlendState&, float, const CMatrix3x4&, ERenderPassType);   // slot 9  0x00B81640
protected:
    virtual bool CalcAndSetRunState();                                   // slot 8  0x00B80780
};
FABLE_STATIC_ASSERT(sizeof(CEngineClothSimulation2DAnimatedMesh) == 0xB4);
#endif
