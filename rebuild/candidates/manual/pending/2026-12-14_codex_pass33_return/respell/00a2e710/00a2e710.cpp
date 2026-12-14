// Leaf: ?IsContainingPoint@C3DMeshVolume@@QBE_NABVC3DVector@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_MESH_VOLUME_POINT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#include "engine/C3DMeshVolume.h"
#include "engine/CContainmentVolume.h"
#include "engine/C3DVector.h"

bool C3DMeshVolume::IsContainingPoint(const C3DVector& point) const
{
    return ConvexVolume->IsContainingPoint(point);
}
