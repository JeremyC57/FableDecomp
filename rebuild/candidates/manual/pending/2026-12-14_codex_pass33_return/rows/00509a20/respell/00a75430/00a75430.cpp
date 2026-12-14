// Flags: /O2 /Oy /W3
// Leaf: ?IsContainingPoint@CContainmentVolume@@QBE_NABVC3DVector@@@Z
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#include "engine/CContainmentVolume.h"
#include "engine/CPlane.h"

class CIsContainingPoint {
public:
    CIsContainingPoint(const C3DVector& point) : Point(point) { }
    bool operator()(const CPlane& plane) const {
        return Point.Z * plane.Normal.Z + Point.Y * plane.Normal.Y + Point.X * plane.Normal.X - plane.Distance > 0.0f;
    }
private:
    C3DVector Point;
};

bool CContainmentVolume::IsContainingPoint(const C3DVector& point) const {
    return IsContaining(CIsContainingPoint(point));
}
