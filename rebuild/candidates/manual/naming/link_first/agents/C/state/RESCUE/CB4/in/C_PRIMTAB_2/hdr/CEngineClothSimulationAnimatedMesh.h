// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONANIMATEDMESH
#ifndef FABLE_ENGINE_CENGINECLOTHSIMULATIONANIMATEDMESH_H
#define FABLE_ENGINE_CENGINECLOTHSIMULATIONANIMATEDMESH_H
#include "rebuild_abi.h"
class C3DAnimationBlendState;
class C3DMesh2;
class C3DPrimitive2;
class CEngineSubPrimitiveAnimatedMesh;
class CMatrix3x4;
enum ERenderPassType;
#ifndef FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33
#define FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33
#endif
#include "engine/CEngineClothSimulationMeshBase.h"
class C3DMeshInfo;
class CEngineInternalPrimitiveAnimatedMesh;
class CEngineClothSimulationAnimatedMesh : public CEngineClothSimulationMeshBase {
public:
    CEngineClothSimulationAnimatedMesh(const C3DMeshInfo* meshInfo, unsigned long primitiveIndex, CEngineInternalPrimitiveAnimatedMesh* owner);
    virtual void RunSimulation();                                                                                            // slot 6 0x00B82100
protected:
    virtual bool CalcAndSetRunState();                                                                                       // slot 8 0x00B81230
public:
    virtual void Render(const C3DPrimitive2&, const CEngineSubPrimitiveAnimatedMesh&, const C3DMesh2&, const C3DAnimationBlendState&, const C3DAnimationBlendState&, float, const CMatrix3x4&, ERenderPassType); // slot 9 0x00B814B0
    // the destructor is implicit (compiler-made in the PDBs)
};
#endif
#endif
