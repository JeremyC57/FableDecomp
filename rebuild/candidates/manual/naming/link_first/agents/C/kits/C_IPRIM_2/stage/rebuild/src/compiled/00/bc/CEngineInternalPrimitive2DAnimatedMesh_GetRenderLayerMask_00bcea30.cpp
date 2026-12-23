// CEngineInternalPrimitive2DAnimatedMesh::GetRenderLayerMask() const -- the 2D render layer bit
// Leaf: ?GetRenderLayerMask@CEngineInternalPrimitive2DAnimatedMesh@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCEA30.
// Identity: slot 35 of CEngineInternalPrimitive2DAnimatedMesh's vftable 0x012A7A44, inherited by its derived classes' tables; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DANIMATEDMESH
#include "engine/CEngineInternalPrimitive2DAnimatedMesh.h"
unsigned long CEngineInternalPrimitive2DAnimatedMesh::GetRenderLayerMask() const
{
    return 0x80000000;
}
