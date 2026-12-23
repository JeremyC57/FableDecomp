// Leaf: ?CEngineInternalPrimitiveOcclusionGroup_GetBoundingBoxWorldSpace@@YI_NPAVCEngineInternalPrimitiveOcclusionGroup@@HAAVC3DBoundingBox@@@Z
// CEngineInternalPrimitiveOcclusionGroup::GetBoundingBoxWorldSpace @ 00bacba0
#include "engine/CEngineInternalPrimitiveOcclusionGroup.h"  // retyped onto the PDB layout; byte parity re-verified
class C3DBoundingBox { public: float mn[3]; float mx[3]; };

// helper @ 0xb92d10 : native thiscall member
// bool CEngineSceneGrid::GetCellBoundingBox(C3DBoundingBox&, unsigned long, unsigned long) (Ego_r.pdb)
class CEngineSceneGrid { public:
    bool GetCellBoundingBox(C3DBoundingBox& bbox, unsigned long f58, unsigned long f5c);
};


bool __fastcall CEngineInternalPrimitiveOcclusionGroup_GetBoundingBoxWorldSpace(
        CEngineInternalPrimitiveOcclusionGroup* self, int /*edx*/, C3DBoundingBox& bbox)
{
    return self->Grid->GetCellBoundingBox(bbox, (unsigned long)(self->GridX), (unsigned long)(self->GridY));
}