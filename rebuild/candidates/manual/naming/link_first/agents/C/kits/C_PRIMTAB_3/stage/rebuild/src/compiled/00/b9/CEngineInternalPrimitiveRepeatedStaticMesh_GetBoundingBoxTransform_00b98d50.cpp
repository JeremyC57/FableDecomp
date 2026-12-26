// CEngineInternalPrimitiveRepeatedStaticMesh::GetBoundingBoxTransform(CMatrix3x4& matrix) -- the matrix of the primitive's bounding box; always true
// Leaf: ?GetBoundingBoxTransform@CEngineInternalPrimitiveRepeatedStaticMesh@@UAE_NAAVCMatrix3x4@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B98D50, slot 16 of the class table 0x012A3F4C. Name: Ego_r.pdb and FableWin.pdb.
// Callee: C3DBoundingBox::CalculateMatrix 0x00ADEBC0 on BoundingBox (+0x58).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGBOX_CALCULATE_MATRIX_PASS32
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH
#include "engine/CEngineInternalPrimitiveRepeatedStaticMesh.h"

bool CEngineInternalPrimitiveRepeatedStaticMesh::GetBoundingBoxTransform(CMatrix3x4& matrix)
{
    BoundingBox.CalculateMatrix(matrix);
    return true;
}
