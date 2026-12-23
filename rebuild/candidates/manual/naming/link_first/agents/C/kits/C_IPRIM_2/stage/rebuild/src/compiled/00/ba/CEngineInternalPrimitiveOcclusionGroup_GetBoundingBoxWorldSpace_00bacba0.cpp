// CEngineInternalPrimitiveOcclusionGroup::GetBoundingBoxWorldSpace(C3DBoundingBox& box) -- the bounding box of the group's grid cell
// Leaf: ?GetBoundingBoxWorldSpace@CEngineInternalPrimitiveOcclusionGroup@@UAE_NAAVC3DBoundingBox@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BACBA0.
// Identity: slot 17 of CEngineInternalPrimitiveOcclusionGroup's vftable 0x012A5364 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEOCCLUSIONGROUP
#include "engine/CEngineInternalPrimitiveOcclusionGroup.h"
class CEngineSceneGrid {
public:
    bool GetCellBoundingBox(C3DBoundingBox& bbox, unsigned long x, unsigned long y);   // 0x00B92D10
};
bool CEngineInternalPrimitiveOcclusionGroup::GetBoundingBoxWorldSpace(C3DBoundingBox& box)
{
    return Grid->GetCellBoundingBox(box, GridX, GridY);
}
