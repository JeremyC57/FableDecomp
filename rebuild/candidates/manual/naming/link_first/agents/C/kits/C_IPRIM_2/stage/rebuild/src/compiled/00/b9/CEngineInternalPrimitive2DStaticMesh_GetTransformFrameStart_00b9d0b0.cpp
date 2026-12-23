// CEngineInternalPrimitive2DStaticMesh::GetTransformFrameStart(CMatrix3x4&) const -- the transform at the frame's start is ObjectTransform itself; always true
// Leaf: ?GetTransformFrameStart@CEngineInternalPrimitive2DStaticMesh@@UBE_NAAVCMatrix3x4@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B9D0B0.
// Identity: slot 30 of CEngineInternalPrimitive2DStaticMesh's vftable 0x012A42E4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DSTATICMESH
#include "engine/CEngineInternalPrimitive2DStaticMesh.h"
bool CEngineInternalPrimitive2DStaticMesh::GetTransformFrameStart(CMatrix3x4& transform) const
{
    transform = ObjectTransform;
    return true;
}
