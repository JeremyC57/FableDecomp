// Leaf: ?FastBuildFromPoints@C3DBoundingSphere@@QAEXPBVC3DVector@@J@Z
// Flags: /O2 /Oy /W3
// FableWin lib_3d_bounding_sphere.obj, 0338AD30, pointer/count overload.
// VC7.1 generates the four-at-a-time radius scans from the original unsigned loops.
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
