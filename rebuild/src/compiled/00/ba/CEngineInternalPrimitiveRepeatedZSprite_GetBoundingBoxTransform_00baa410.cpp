// CEngineInternalPrimitiveRepeatedZSprite::GetBoundingBoxTransform(CMatrix3x4& transform) -- the group's own bounding box as a matrix; always true
// Leaf: ?GetBoundingBoxTransform@CEngineInternalPrimitiveRepeatedZSprite@@UAE_NAAVCMatrix3x4@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BAA410.
// Identity: slot 16 of CEngineInternalPrimitiveRepeatedZSprite's vftable 0x012A524C and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_C3DBOUNDINGBOX_CALCULATE_MATRIX_PASS32
#include "engine/CEngineInternalPrimitiveRepeatedZSprite.h"
bool CEngineInternalPrimitiveRepeatedZSprite::GetBoundingBoxTransform(CMatrix3x4& transform)
{
    BoundingBox.CalculateMatrix(transform);
    return true;
}
