// CEngineInternalPrimitive2DStaticMesh::SetObjectTransform(const CMatrix3x4&) -- copies the matrix into ObjectTransform; always true
// Leaf: ?SetObjectTransform@CEngineInternalPrimitive2DStaticMesh@@UAE_NABVCMatrix3x4@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B9D090.
// Identity: slot 22 of CEngineInternalPrimitive2DStaticMesh's vftable 0x012A42E4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DSTATICMESH
#include "engine/CEngineInternalPrimitive2DStaticMesh.h"
bool CEngineInternalPrimitive2DStaticMesh::SetObjectTransform(const CMatrix3x4& transform)
{
    ObjectTransform = transform;
    return true;
}
