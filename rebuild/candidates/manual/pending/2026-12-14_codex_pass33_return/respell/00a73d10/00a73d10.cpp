// Leaf: ?GetNavigationLevelAt@CPhysicsMesh@@QBEJABVC3DVector@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_MESH_VOLUME_POINT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#include "engine/C3DMeshVolume.h"
#include "engine/CContainmentVolume.h"
#include "engine/C3DVector.h"
#include "engine/CPhysicsMesh.h"

long CPhysicsMesh::GetNavigationLevelAt(const C3DVector& position) const
{
    long count = NavigationContainmentVolumes.size();
    if (count) {
        for (long i = 0; i < count; ++i) {
            const std::pair<long, C3DMeshVolume>& level = NavigationContainmentVolumes[i];
            if (level.second.IsContainingPoint(position))
                return level.first;
        }
    }
    return 0;
}
