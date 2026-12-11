#define FABLE_RETAIL_CPLANE_DISTANCE_GROUP_PRODUCTS_PASS32
#define FABLE_RETAIL_CMATRIX3X4_ZSPRITE_SOURCE_GEOMETRY_PASS26
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_SOURCE_DEST_SUMS
// Leaf: ?ClipBox@CEngineCamera@@QBE_NABVCMatrix3x4@@@Z
// Retail: 0x00B30610, 710 bytes, const thiscall.
// Ego_d names and scopes from engine_camera.obj.
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_CLIPBOX
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CEngineCamera.h"

bool CEngineCamera::ClipBox(const CMatrix3x4& unit_to_world) const
{
    C3DVector points[8];
    unit_to_world.TransformPoint(C3DVector(-1.0f, -1.0f, -1.0f), points[0]);
    unit_to_world.TransformPoint(C3DVector(1.0f, -1.0f, -1.0f), points[1]);
    unit_to_world.TransformPoint(C3DVector(-1.0f, 1.0f, -1.0f), points[2]);
    unit_to_world.TransformPoint(C3DVector(1.0f, 1.0f, -1.0f), points[3]);
    unit_to_world.TransformPoint(C3DVector(-1.0f, -1.0f, 1.0f), points[4]);
    unit_to_world.TransformPoint(C3DVector(1.0f, -1.0f, 1.0f), points[5]);
    unit_to_world.TransformPoint(C3DVector(-1.0f, 1.0f, 1.0f), points[6]);
    unit_to_world.TransformPoint(C3DVector(1.0f, 1.0f, 1.0f), points[7]);

    for (unsigned long c_plane = 0; c_plane < 4; ++c_plane) {
        bool outside = true;
        const CPlane& plane = FrustrumPlanes[c_plane];
        for (unsigned long c_point = 0; c_point < 8; ++c_point) {
            if (plane.GetShortestDistanceFromPoint(points[c_point]) < 0.0f) {
                outside = false;
                break;
            }
        }
        if (outside)
            return false;
    }
    return true;
}
