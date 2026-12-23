// CEngineInternalPrimitive2DStaticMesh::GetBoundingBoxTransform(CMatrix3x4& transform) -- the mesh's object-space bounding box as a matrix, post-multiplied by the object transform; always true
// Leaf: ?GetBoundingBoxTransform@CEngineInternalPrimitive2DStaticMesh@@UAE_NAAVCMatrix3x4@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B9E290.
// Identity: slot 16 of CEngineInternalPrimitive2DStaticMesh's vftable 0x012A42E4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: C3DBoundingBox::CalculateMatrix(CMatrix3x4&) const @ 0x00ADEBC0 (on a 24-byte copy of the box).
// Shape: byte twin of CEngineInternalPrimitiveStaticMesh::GetBoundingBoxTransform 0x00B9D980; the box is returned by value (the frame copy),
//   PostMultiply copies the left operand (`rep movsd`) and writes the twelve sums through SetMultiply.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DSTATICMESH
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX_CALCULATE_MATRIX_PASS32
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_PREMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_POSTMULTIPLY
#include "engine/CEngineInternalPrimitive2DStaticMesh.h"
#include "engine/C3DMeshInfo.h"
bool CEngineInternalPrimitive2DStaticMesh::GetBoundingBoxTransform(CMatrix3x4& transform)
{
    MeshInfo->GetBoundingBox().CalculateMatrix(transform);
    transform.PostMultiply(ObjectTransform);
    return true;
}
