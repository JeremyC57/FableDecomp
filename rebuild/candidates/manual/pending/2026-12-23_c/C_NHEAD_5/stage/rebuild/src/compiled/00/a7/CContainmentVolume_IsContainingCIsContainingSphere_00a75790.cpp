// CContainmentVolume::IsContaining<CIsContainingSphere>(const CIsContainingSphere& test) const -- true when the sphere's centre lies less than Radius behind every containment plane
// Leaf: ??$IsContaining@VCIsContainingSphere@@@CContainmentVolume@@ABE_NABVCIsContainingSphere@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A75790, 88 bytes (+ int3 padding), `ret 4`. No callees.
// Name: Ego_r.pdb, FableWin.pdb (private). The sibling for a point is 0x00A75730, the one for a part of a sphere 0x00A757F0.
// Body: IsContaining<TTest> stands in engine/CContainmentVolume.h; this file has the test and the instance.
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CALCULATE_PASS32
#define FABLE_RETAIL_CCONTAINMENTVOLUME_ISCONTAINING_BODY   // the loop itself
#include "engine/CContainmentVolume.h"
#include "engine/CPlane.h"

// Ego_r.pdb: CIsContainingSphere { C3DVector Point; float Radius; }, 16 bytes. No shared header has it.
class CIsContainingSphere {
public:
    C3DVector Point;
    float Radius;
    bool operator()(const CPlane& plane) const { return plane.GetShortestDistanceFromPoint(Point) > -Radius; }
};

template bool CContainmentVolume::IsContaining<CIsContainingSphere>(const CIsContainingSphere& test) const;
