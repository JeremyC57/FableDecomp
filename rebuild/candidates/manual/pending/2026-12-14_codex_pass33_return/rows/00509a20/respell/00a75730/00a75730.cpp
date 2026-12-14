// Flags: /O2 /Oy /W3
// Leaf: ??$IsContaining@VCIsContainingPoint@@@CContainmentVolume@@ABE_NABVCIsContainingPoint@@@Z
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

template<class TTest>
bool CContainmentVolume::IsContaining(const TTest& test) const {
    bool contained = true;
    unsigned long i = 0;
    while (contained && i < Size) {
        if (!test(ContainmentPlanes[i]))
            contained = false;
        else
            ++i;
    }
    return contained;
}
template bool CContainmentVolume::IsContaining<CIsContainingPoint>(const CIsContainingPoint&) const;
