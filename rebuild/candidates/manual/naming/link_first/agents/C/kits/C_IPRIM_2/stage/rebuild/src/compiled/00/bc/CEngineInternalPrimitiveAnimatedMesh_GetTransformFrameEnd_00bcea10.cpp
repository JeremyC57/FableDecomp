// CEngineInternalPrimitiveAnimatedMesh::GetTransformFrameEnd(CMatrix3x4&) const -- the object matrix from the end position and orientation; always true
// Leaf: ?GetTransformFrameEnd@CEngineInternalPrimitiveAnimatedMesh@@UBE_NAAVCMatrix3x4@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCEA10.
// Identity: slot 31 of CEngineInternalPrimitiveAnimatedMesh's vftable 0x012A79B4, inherited by its derived classes' tables; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callee: the static CEngineInternalPrimitiveMeshBase::CalcObjectMatrix @ 0x00BEBAA0.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_WORLDPOS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_CALCOBJECTMATRIX
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
bool CEngineInternalPrimitiveAnimatedMesh::GetTransformFrameEnd(CMatrix3x4& transform) const
{
    CalcObjectMatrix(transform, WorldPos.EndPosition, Orientation.EndOrientation, Scale);
    return true;
}
