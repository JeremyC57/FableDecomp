// Leaf: ?FastBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@J@Z
// Flags: /O2 /Oy /W3
// Option S owner: lib_3d_bounding_sphere.obj
//   00ADD690 ?FastBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@J@Z
//   00ADD920 ?AccurateBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@JM@Z
// FableWin 0338AD30 and 0338B000, the contiguous pointer/count overloads.
// VC7.1 generates the four-at-a-time radius scans from the original unsigned loops.
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_ACCURATEBUILD
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_FASTBUILD
#include "engine/C3DVector.h"
#include "engine/C3DBoundingSphere.h"

void C3DBoundingSphere::FastBuildFromPoints(const C3DVector* points, long count)
{
    C3DVector min_coords(0.0f, 0.0f, 0.0f);
    C3DVector max_coords(0.0f, 0.0f, 0.0f);
    for (long p = 0; p < count; ++p) {
        const C3DVector& position = points[p];
        min_coords.X = min_coords.X < position.X ? min_coords.X : position.X;
        min_coords.Y = min_coords.Y < position.Y ? min_coords.Y : position.Y;
        min_coords.Z = min_coords.Z < position.Z ? min_coords.Z : position.Z;
        max_coords.X = max_coords.X > position.X ? max_coords.X : position.X;
        max_coords.Y = max_coords.Y > position.Y ? max_coords.Y : position.Y;
        max_coords.Z = max_coords.Z > position.Z ? max_coords.Z : position.Z;
    }
    Center = C3DVector((min_coords.X + max_coords.X) * 0.5f,
                       (min_coords.Y + max_coords.Y) * 0.5f,
                       (min_coords.Z + max_coords.Z) * 0.5f);
    float max_sqr_radius = 0.0f;
    for (unsigned long p = 0; p < count; ++p) {
        const C3DVector& position = points[p];
        float sqr_radius = (position - Center).GetSquaredMagnitude();
        if (max_sqr_radius < sqr_radius)
            max_sqr_radius = sqr_radius;
    }
    Radius = GFRoot(max_sqr_radius);
}


void C3DBoundingSphere::AccurateBuildFromPoints(const C3DVector* points, long count, float error)
{
    FastBuildFromPoints(points, count);
    if (count == 0)
        return;
    float movement_vec = 0.25f;
    float best_sqr_radius = 1e30f;
    C3DVector best_center(Center);
    while (movement_vec > error) {
        float max_sqr_radius = 0.0f;
        long max_point_id = 0;
        for (unsigned long c_point = 0; c_point < count; ++c_point) {
            const C3DVector& position = points[c_point];
            float sqr_radius = (position - Center).GetSquaredMagnitude();
            if (sqr_radius > max_sqr_radius) {
                max_sqr_radius = sqr_radius;
                max_point_id = c_point;
            }
        }
        if (max_sqr_radius < best_sqr_radius) {
            best_center = Center;
            best_sqr_radius = max_sqr_radius;
            Center += (points[max_point_id] - Center) * movement_vec;
        } else {
            Center += (points[max_point_id] - Center) * movement_vec;
            movement_vec *= 0.75;
        }
    }
    Center = best_center;
    Radius = GFRoot(best_sqr_radius);
}
